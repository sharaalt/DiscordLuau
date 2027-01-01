#include "core/Networking/DiscordClient.hpp"

namespace ErrorHandlers {
	static void heartbeatError(const boost::system::error_code ec) {
		if (ec) {
			std::cerr << "[DiscordClient] - An error occured while handling heartbeat: " << ec.message() << '\n';
			return; 
		}
	}
}

DiscordClient::DiscordClient(asio::io_context& context) : _context(context), _strand(asio::make_strand(_context)), _timer(_context), _ackTimer(context), _networkManager(context, _dispatcher, _httpManager) {
	// Initalze the websocket.
	_networkManager.connect(host, port, path);

	_restApi = std::make_shared<RestAPI>(_token, _httpManager);

	this->initalize();
}

// ==================
// === Public API ===
// ==================
void DiscordClient::connect(const std::string& token, const int& intents) {
	// Move the intents and token.
	_token = std::move(token);
	_intents = intents;

	std::cout << _token << '\n';
}

void DiscordClient::disconnect() {
	_dispatcher->once("NetworkDisconnect", [this](const nlohmann::json&) {
		DEBUG_PRINT("Sucessfully disconnected the websocket connection.");
		_context.stop();
	});

	// Close the websocket connection.
	_networkManager.close();
}

LuauContext DiscordClient::returnContext() {
	return { *this, std::weak_ptr<RestAPI>(_restApi), std::weak_ptr<EventDispatcher>(_dispatcher) };
}

// ==================
// === Private API ==
// ==================
void DiscordClient::initalize() {
	// Event Dispatcher Handlers
	_dispatcher->on("NetworkEvent", [this](const nlohmann::json& data) {
		DEBUG_PRINT("Data recieved from websocket.");

		// Get the OP code and handle it.
		int opCode = data["op"];
		_messageRouter.handleCode(opCode, data);
	});

	// OP Code Handlers
	_messageRouter.addHandler(0, [this](const nlohmann::json& data) {
		DEBUG_PRINT("Event dispatched.");
		
		// Retrieve the "t" field.
		const std::string tField = data["t"];

		// Retrieve the new sequence number.
		int sequenceNumber = data["s"];
		_sequenceNumber = sequenceNumber;


		if (eventMap.contains(tField)) {
			const std::string& fieldName = eventMap.at(tField);
			std::cout << "Inbound Field: " << fieldName << '\n';
			_dispatcher->emit(fieldName, data);
			
			if (fieldName == "ready") {
				identified = true;
				return;
			};
		} else {
			DEBUG_WARN("Event {} not mapped.", tField);
		}
	});

	_messageRouter.addHandler(1, [this](const nlohmann::json& data) {
		std::cout << data << '\n';
	});

	_messageRouter.addHandler(10, [this](const nlohmann::json& data) {
		// Retrieve the heartbeat interval and update the member.
		int heartbeatInterval = data["d"]["heartbeat_interval"];
		_heartbeatInterval = heartbeatInterval;

		this->startHeartbeat();
		this->identify();
	});

	_messageRouter.addHandler(11, [this](const nlohmann::json& data) {
		// Cancel the ack timer and confirm processing has been completed.
		heartbeatType.HeartbeatProcessing = false;
		_ackTimer.cancel();
	});
}

void DiscordClient::identify() {
	// If already identified return.
	if (identified) {
		DEBUG_WARN("Already identified.");
		return;
	}

	// Create the basic identification payload.
	nlohmann::json botData = {
		{ "op", 2, },
		{ "d",{
			{ "token", _token },
			{ "intents", _intents },
			{ "properties",{
				{ "$os", "NULL" },
				{ "$browser", "NULL" },
				{ "$device", "NULL" },
			}},
		}}
	};

	// Write the data to the websocket.
	_networkManager.asyncWrite(botData);
}

void DiscordClient::startHeartbeat() {
	// If the heartbeat is active no need to begin a new one.
	if (heartbeatType.HeartbeatActive) {
		DEBUG_WARN("Heartbeat already active.");
		return;
	}

	// Set the heartbeat active to true and schedule the heartbeat.
	heartbeatType.HeartbeatActive = true;
	this->scheduleHeartbeat();
}

void DiscordClient::scheduleAckTimer() {
	_ackTimer.expires_after(std::chrono::milliseconds(_heartbeatInterval));
	_ackTimer.async_wait(asio::bind_executor(
		_strand,
		[this](const boost::system::error_code ec) {
			if (ec == asio::error::operation_aborted) return;

			if (ec) {
				DEBUG_ERROR("An error has occured: {}", ec.message());
				return;
			}

			if (heartbeatType.HeartbeatProcessing) {
				DEBUG_WARN("OP Code 11 has not been recieved within the allotted time.");
				this->handleDisconnect();
				return;
			}
		}
	));
}

void DiscordClient::scheduleHeartbeat() {
	if (heartbeatType.HeartbeatScheduled) {
		DEBUG_WARN("A heartbeat is already scheduled.");
		return;
	}

	heartbeatType.HeartbeatScheduled = true;
	DEBUG_PRINT("Heartbeat event scheduled.");

	// Setup timer.
	_timer.expires_after(std::chrono::milliseconds(_heartbeatInterval));
	_timer.async_wait(asio::bind_executor(
		_strand, 
		[this](const boost::system::error_code ec) {
			// Update error handling.
			if (ec == asio::error::operation_aborted) return;

			if (ec) {
				DEBUG_ERROR("An error occured while waiting for timer: {}", ec.message());

				heartbeatType.HeartbeatScheduled = false;
				ErrorHandlers::heartbeatError(ec);
				return;
			}

			// Send the heartbeat data.
			this->sendHeartbeat();
		}
	));

}

void DiscordClient::sendHeartbeat() {
	// Create new heartbeat data and write it to the gateway.
	nlohmann::json heartbeatData = {
		{ "op", 1 },
		{ "d", _sequenceNumber },
	};

	_networkManager.asyncWrite(heartbeatData);

	// Update state variables.
	heartbeatType.HeartbeatProcessing = true;
	heartbeatType.HeartbeatScheduled = false;

	// Indicate the heartbeat has been sent.
	DEBUG_PRINT("Heartbeat sent.");

	// Schedule the next heartbeat and the ack timer.
	this->scheduleAckTimer();
	this->scheduleHeartbeat();
}

void DiscordClient::handleDisconnect() {
	if (reconnecting) {
		DEBUG_WARN("Already reconnecting.");
		return;
	}

	// Change the heartbeat states.
	heartbeatType.HeartbeatProcessing = false;
	heartbeatType.HeartbeatScheduled = false;
	heartbeatType.HeartbeatActive = false;

	// Dump the active timer and print a reconnection message.
	_timer.cancel();
	_ackTimer.cancel();

	DEBUG_PRINT("Attempting to reconnect with websocket.");

	// Close the websocket connection & call reconnect.
	_networkManager.close();
	this->reconnect();
}

void DiscordClient::reconnect() {
	// If reconnecting is true return, we're already reconnecting.
	if (reconnecting) {
		DEBUG_WARN("Already reconnecting.");
		return;
	}

	// Connect a dispatcher to network connect.
	_dispatcher->once("NetworkConnect", [this](const nlohmann::json&) {
		this->reconnecting = false;
	});

	// Reconnect to the websocket and set reconnecting to true.
	reconnecting = true;
	_networkManager.connect(host, port, path);
}