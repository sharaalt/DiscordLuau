#include <luau/Bindings/Core/RestAPI/RestApiBindings.hpp>

void RestApiBindings::registerBindings(lua_State& _state, LuauContext& context) {
	// Create a new table for our bindings.
	lua_createtable(&_state, 0, 5);

	// Push the context as light user data to be used later.
	lua_pushlightuserdata(&_state, &context);
	lua_setfield(&_state, LUA_REGISTRYINDEX, "LuauContext");

	// Push the functions.
	lua_pushcfunction(&_state, RestApiNative::post, "post");
	lua_setfield(&_state, -2, "post");

	lua_pushcfunction(&_state, RestApiNative::put, "put");
	lua_setfield(&_state, -2, "put");

	lua_pushcfunction(&_state, RestApiNative::patch, "patch");
	lua_setfield(&_state, -2, "patch");

	lua_pushcfunction(&_state, RestApiNative::get, "get");
	lua_setfield(&_state, -2, "get");

	lua_pushcfunction(&_state, RestApiNative::delete_, "delete");
	lua_setfield(&_state, -2, "delete");

	// Set the global table.
	lua_setglobal(&_state, "__RestApiNative");
}