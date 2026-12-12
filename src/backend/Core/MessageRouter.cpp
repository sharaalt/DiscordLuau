#include "core/Utils/MessageRouter.hpp"

void MessageRouter::handleCode(const int& opCode, const nlohmann::json& data) {
	// Access the OP codes handler.
	const auto handler = handlers.find(opCode);

	// If there is no assigned handler return.
	if (handler == handlers.end()) {
		DEBUG_WARN("No handler assigned OP Code to: {}", opCode);
		return;
	}

	// Pop the handler and pass the data through.
	DEBUG_PRINT("Handler at OP Code: {} called.", opCode);
	handler->second(data);
}

void MessageRouter::addHandler(const int& opCode, Handler handler) {
	// Create a new OP code register and add the handler.
	auto result = handlers.try_emplace(opCode, std::move(handler));

	// If second is true we successfully registered the OP code.
	if (result.second) {
		DEBUG_PRINT("Added handler to OP Code: {}", opCode);
		return;
	}

	// If not the OP code already has an existing handler.
	DEBUG_WARN("Handler already registered for OP Code: {}", opCode);
}

void MessageRouter::removeHandler(const int& opCode) {
	// Erase the OP code.
	auto opCodeHandler = handlers.erase(opCode);

	// If the OP code was erased print success.
	if (opCodeHandler) {
		DEBUG_PRINT("Successfully deleted OP Code: {}", opCode);
		return;
	}

	// If the OP code wasnt erased print a warning.
	DEBUG_WARN("{} has no registered handler.", opCode);
}