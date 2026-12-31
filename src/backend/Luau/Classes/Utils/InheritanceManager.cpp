#include <luau/InheritanceManager.hpp>

int InheritanceManager::searchCache(const int& classId, lua_State& state, const std::string& functionName) {
	return 0;
}

int InheritanceManager::searchFunction(const int& classId, lua_State& state, const std::string& functionName) {
	DEBUG_WARN("No function exists with the name: {}", functionName);
	return 0;
}

int InheritanceManager::searchProperty(const int& classId, lua_State& state, const std::string& propertyName) {
	return 0;
}