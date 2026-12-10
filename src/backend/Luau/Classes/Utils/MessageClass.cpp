#include <luau/Bindings/Utils/Message/MessageClass.hpp>

MessageClass::MessageClass(const nlohmann::json& data, std::weak_ptr<RestAPI> restApi) : SnowflakeClass(data), _data(data), _restApi(restApi) {}

// ==================
// === Public API ===
// ==================
void MessageClass::reply(std::string& message) {
	// Lock up the restAPI.
	auto lockedApi = _restApi.lock();

	// Construct the endpoint and body.
	const std::string endpoint = "/api/v10/channels/" + _data["d"]["channel_id"].get<std::string>() + "/messages";
	const nlohmann::json body = {
		{ "content", message }
	};

	// Pass it onto the rest API.
	lockedApi->post(body, endpoint);
}

bool MessageClass::isBot() const {
	// If the bot value exists pass it.
	if (_data["d"]["author"].contains("bot")) {
		return _data["d"]["author"]["bot"].get<bool>();
	}

	// If not fall back to false.
	return false;
}

// ===================
// === Private API ===
// ===================
