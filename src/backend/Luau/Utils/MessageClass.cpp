#include <luau/Bindings/Utils/MessageClass.hpp>

MessageClass::MessageClass(const nlohmann::json& data) : _data(data) {}

void MessageClass::helloWorld() {
	std::cout << "Hello from the Class!" << '\n';
	std::cout << _data["t"] << '\n';
}


// ===================
// === Private API ===
// ===================
