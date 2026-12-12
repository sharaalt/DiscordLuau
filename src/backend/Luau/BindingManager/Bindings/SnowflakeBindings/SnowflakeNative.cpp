#include <luau/Bindings/Utils/Snowflake/SnowflakeNative.hpp>

int SnowflakeNative::index(lua_State* state) {
	// Retrive the key
	const char* key = luaL_checkstring(state, 2);

	// Loop through the known metatable functions.
	for (const auto& [name, func] : methods) {
		if (std::strcmp(name.c_str(), key) == 0) {
			lua_pushcfunction(state, func, name.c_str());
			return 1;
		}
	}

	// Loop through the known metatable properties.
	for (const auto& [name, getter] : properties) {
		if (std::strcmp(name.c_str(), key) == 0) {
			getter(state);
			return 1;
		}
	}

	std::cout << "Key: " << key << '\n';

	luaL_error(state, "[SnowflakeNativeIndex] - Error accessing key %s in metatable.", key);
}

int SnowflakeNative::id(lua_State* state) {
	// Retrive the shared pointer pointer and "get" it.
	auto* staticData = static_cast<std::shared_ptr<SnowflakeClass>*>(lua_touserdata(state, 1));
	auto baseSnowflake = staticData->get();

	// Invoke the getId function.
	const std::string id = baseSnowflake->getId();
	
	// Push the string to the luau stack.
	lua_pushstring(state, id.c_str());

	return 1;
}

int SnowflakeNative::createdAt(lua_State* state) {
	// Retrive the shared pointer and "get" it.
	auto* staticData = static_cast<std::shared_ptr<SnowflakeClass>*>(lua_touserdata(state, 1));
	auto baseSnowflake = staticData->get();

	// Invoke the getCreatedAt function.
	const std::string createdAt = baseSnowflake->getCreatedAt();

	// Push the string to the stack.
	lua_pushstring(state, createdAt.c_str());

	return 1;
}