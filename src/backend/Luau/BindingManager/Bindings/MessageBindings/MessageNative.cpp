#include <luau/Bindings/Utils/Message/MessageNative.hpp>

int MessageNative::index(lua_State* state) {
	// Retrive the key
	const char* key = luaL_checkstring(state, 2);

	InheritanceManager::searchCache(1, *state, key);

	// Loop through the known metatable functions.
	//for (const auto& [name, func] : methods) {
	//	if (std::strcmp(name.c_str(), key) == 0) {
	//		lua_pushcfunction(state, func, name.c_str());
	//		return 1;
	//	}
	//}

	//// Loop through the known metatable properties.
	//for (const auto& [name, getter] : properties) {
	//	if (std::strcmp(name.c_str(), key) == 0) {
	//		getter(state);
	//		return 1;
	//	}
	//}

	//// Loop through the known inherited methods/properties.
	//for (const auto& [name, tag] : inheritedMethods) {
	//	if (std::strcmp(name.c_str(), key) == 0) {
	//		// Get the associated metatable.
	//		lua_getuserdatametatable(state, tag);
	//		lua_getfield(state, -1, "__index");

	//		// Copy the original key and userdata.
	//		lua_pushvalue(state, 1);
	//		lua_pushvalue(state, 2);

	//		// Remove the mt.
	//		lua_remove(state, 3);

	//		// Execute the __index function as a pcall.
	//		if (lua_pcall(state, 2, 1, 0) != LUA_OK) {
	//			luaL_error(state, "[MessageNativeIndex] - An error occured while invoking metatable index function: %s", lua_tostring(state, -1));
	//		}

	//		return 1;
	//	}	
	//}

	luaL_error(state, "[MessageNativeIndex] - Error accessing key %s in metatable.", key);
}

int MessageNative::reply(lua_State* state) {
	// If theres not 2 variables passed (self and message) throw an err.
	if (lua_gettop(state) != 2) {
		luaL_error(state, "[MessageNativeReply] - 2 variables must be passed.\n");
		return 0;
	}

	// Retrive the shared pointer pointer and "get" it.
	auto* staticData = static_cast<std::shared_ptr<MessageClass>*>(lua_touserdata(state, 1));
	auto baseMessage = staticData->get();

	// Check and retrive the string value.
	std::string message = luaL_checkstring(state, 2);

	baseMessage->reply(message);

	return 1;
}

int MessageNative::isBot(lua_State* state) {
	// Retrive the shared pointer pointer and "get" it.
	auto* staticData = static_cast<std::shared_ptr<MessageClass>*>(lua_touserdata(state, 1));
	auto baseMessage = staticData->get();

	// Push the boolean onto the stack.
	const bool isBot = baseMessage->isBot();
	lua_pushboolean(state, isBot);

	return 1;
}