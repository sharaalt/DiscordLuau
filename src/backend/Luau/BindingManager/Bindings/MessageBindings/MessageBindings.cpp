#include <luau/Bindings/Utils/Message/MessageBindings.hpp>

void MessageBindings::registerBindings(lua_State& state, LuauContext&) {
	// Create a new metatable.
	luaL_newmetatable(&state, "MessageObj");

	// Configure the index.
	lua_pushcfunction(&state, MessageNative::index, "__index");
	lua_setfield(&state, -2, "__index");

	// Push C functions.
	lua_pushcfunction(&state, MessageNative::reply, "reply");
	lua_setfield(&state, -2, "reply");

	lua_pushcfunction(&state, MessageNative::isBot, "isBot");
	lua_setfield(&state, -2, "isBot");

	// Associate metatable tag.
	lua_setuserdatametatable(&state, 1);
}