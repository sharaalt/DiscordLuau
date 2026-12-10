#include <luau/Bindings/Utils/Snowflake/SnowflakeBindings.hpp>

void SnowflakeBindings::registerBindings(lua_State& state, LuauContext&) {
	// Create a new metatable.
	luaL_newmetatable(&state, "SnowflakeObj");

	// Configure the index.
	lua_pushcfunction(&state, SnowflakeNative::index, "__index");
	lua_setfield(&state, -2, "__index");

	// Push C functions.
	lua_pushcfunction(&state, SnowflakeNative::id, "id");
	lua_setfield(&state, -2, "id");

	lua_pushcfunction(&state, SnowflakeNative::createdAt, "createdAt");
	lua_setfield(&state, -2, "createdAt");

	// Associate the metatable tag.
	lua_setuserdatametatable(&state, 2);
};