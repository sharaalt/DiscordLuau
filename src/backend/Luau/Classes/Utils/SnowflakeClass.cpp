#include <luau/Bindings/Utils/Snowflake/SnowflakeClass.hpp>

SnowflakeClass::SnowflakeClass(const nlohmann::json& data): _data(data) {}

// ==================
// === Public API ===
// ==================
const std::string SnowflakeClass::getId() {
	if (_data["d"].contains("id")) {
		return _data["d"]["id"].get<std::string>();
	}

	return NULL;
}

const std::string SnowflakeClass::getCreatedAt() {
	// Check if the ID exists.
	if (_data["d"].contains("id")) {
		// Get the snowflake and stoi it.
		std::string baseSnowflake = _data["d"]["id"].get<std::string>();
		uint64_t intSnowflake = std::stoull(baseSnowflake) >> 22;
		intSnowflake += 1420070400000;
	
		// Created a timepoint in milliseconds than floor it.
		std::chrono::system_clock::time_point tp{ std::chrono::milliseconds(intSnowflake) };
		auto flooredTime = std::chrono::floor<std::chrono::milliseconds>(tp);

		// Format than return it.
		std::string formatted = std::format( "{:%Y-%m-%d %H:%M:%S}", flooredTime );

		return formatted;
	}
	else {
		std::cerr << "[SnowflakeClass] - No ID parameter exists.\n";
		return NULL;
	}

	return NULL;
}