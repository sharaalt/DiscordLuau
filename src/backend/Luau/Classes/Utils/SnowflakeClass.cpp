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