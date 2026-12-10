#include <luau/Bindings/Core/DiscordBindings.hpp>

void DiscordBindings::registerBindings(lua_State& _state, LuauContext& context) {
	// Create a new table for our bindings.
	lua_createtable(&_state, 0, 3);

	// Push the context as light user data to be used later.
	lua_pushlightuserdata(&_state, &context);
	lua_setfield(&_state, LUA_REGISTRYINDEX, "LuauContext");

	// Push the functions.
	lua_pushcfunction(&_state, DiscordNative::connect, "connect");
	lua_setfield(&_state, -2, "connect");

	lua_pushcfunction(&_state, DiscordNative::disconnect, "disconnect");
	lua_setfield(&_state, -2, "disconnect");

	lua_pushcfunction(&_state, DiscordNative::on, "on");
	lua_setfield(&_state, -2, "on");

	// Set the global table.
	lua_setglobal(&_state, "__DiscordNative");
}