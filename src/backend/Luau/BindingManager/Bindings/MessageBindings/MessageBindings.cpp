#include <luau/Bindings/Utils/MessageBindings.hpp>

void MessageBindings::registerBindings(lua_State& state, LuauContext* context) {
	// Create a new metatable.
	luaL_newmetatable(&state, "MessageObj");

	// Configure the index.
	lua_pushvalue(&state, -1);
	lua_setfield(&state, -2, "__index");

	// Push C functions.
	lua_pushcfunction(&state, MessageNative::reply, "reply");
	lua_setfield(&state, -2, "reply");

	// Associate metatable tag.
	lua_setuserdatametatable(&state, 1);
}