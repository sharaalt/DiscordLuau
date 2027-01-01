#include <luau/Bindings/Core/DiscordNative.hpp>

// ==================
// === Public API ===
// ==================
int DiscordNative::connect(lua_State* state) {
	// Get the context and extract it.
	lua_getfield(state, LUA_REGISTRYINDEX, "LuauContext");
	auto* context = static_cast<LuauContext*>(lua_touserdata(state, -1));

	// Pop the data from the stack.
	lua_pop(state, 1);

	// If the context is a nullptr don't continue.
	if (context == nullptr) {
		luaL_error(state, "[DiscordNativeConnect] - LuauContext cannot be a nullptr.\n");
		return 0;
	}

	// Get the paramters and check if it's correct.
	int params = lua_gettop(state);

	// If there's more or less params we throw an error.
	if (params != 2) {
		std::cout << params << '\n';
		luaL_error(state, "[DiscordNativeConnect] - Not enough or too many parameters we're given.\n");
		return 0;
	}

	// Extract the token and intents than pass it down.
	std::string token = luaL_checkstring(state, 1);
	const int& intents = luaL_checkinteger(state, 2);

	lua_pop(state, 2);

	context->discordClient.connect(token, intents);

	return 0;
}

int DiscordNative::disconnect(lua_State* state) {
	// Get the context and extract it again.
	lua_getfield(state, LUA_REGISTRYINDEX, "LuauContext");
	auto* context = static_cast<LuauContext*>(lua_touserdata(state, -1));

	// Pop the data from the stack.
	lua_pop(state, 1);

	// If the context is a nullptr don't continue.
	if (context == nullptr) {
		luaL_error(state, "[DiscordNativeDisconnect] - LuauContext cannot be a nullptr.\n");
		return 0;
	}

	// Call the disconnect function.
	context->discordClient.disconnect();

	std::cout << "[DiscordNativeDisconnect] - Disconnecting.\n";

	return 0;
}

int DiscordNative::on(lua_State* state) {
	// Get the context and extract it again.
	lua_getfield(state, LUA_REGISTRYINDEX, "LuauContext");
	auto* context = static_cast<LuauContext*>(lua_touserdata(state, -1));

	// Pop the data from the stack.
	lua_pop(state, 1);

	// If the context is a nullptr don't continue.
	if (context == nullptr) {
		luaL_error(state, "[DiscordNativeOn] - LuauContext cannot be a nullptr.\n");
		return 0;
	}

	// Get the paramters and check if it's correct.
	int params = lua_gettop(state);

	// If there's more or less params we throw an error.
	if (params != 2) {
		luaL_error(state, "[DiscordNativeOn] - Not enough or too many parameters were given.\n");
		return 0;
	}

	// Extract the event name and validate the function.
	std::string eventName = luaL_checkstring(state, 1);
	luaL_checktype(state, 2, LUA_TFUNCTION);

	// Retrive the reference from the cache.
	const int refId = ClassManager::searchClass(eventName);
	std::cout << "ReferedId: " << refId << '\n';

	// If there no ref throw and error.
	//if (refId == LUA_NOREF) {
	//	luaL_error(state, "[DiscordNativeOn] - No associated class with the called event.\n");
	//	return 0;
	//}

	// Ref the lua function than pop it.
	int funcRef = lua_ref(state, 2);
	lua_pop(state, 2);

	// Lock the weak event dispatcher pointer.
	auto lockedDispatcher = context->dispatcher.lock();

	// Check if the pointer is valid.
	if (!lockedDispatcher) {
		luaL_error(state, "[DiscordNativeOn] - Dispatcher pointer is invalid.\n");
		return 0;
	}

	// Setup the listener.
	lockedDispatcher->on(eventName, [refId, funcRef, state](const nlohmann::json& data) {
		// Note the current stack size.
		const int top = lua_gettop(state);

		// Get the class ref and retrive the "new" function.
		lua_getref(state, refId);

		// Check if the class table is on the stack.
		if (lua_istable(state, 2)) {
			// Get the "new" function/field.
			lua_getfield(state, 2, "new");
			jsonToTable(state, data);

			// Execute the pcall to create a new class instance.
			if (lua_pcall(state, 1, 1, 0) != LUA_OK) {
				const char* error = lua_tostring(state, -1);
				luaL_error(state, "[DiscordNativeOn] - An error occured while creating a new class: %s\n", error);
			}
		} else {
			DEBUG_ERROR("Type of index 2 is not a table.");
		}

		// Get the function reference and put the new class below it.
		lua_getref(state, funcRef);
		lua_pushvalue(state, 3);

		// Execute the callback pcall function.
		if (lua_pcall(state, 1, 0, 0) != LUA_OK) {
			const char* error = lua_tostring(state, -1);
			std::cout << "Error: " << error << '\n';
			luaL_error(state, "[DiscordNativeOn] - An error occured while executing a protected call: %s\n", error);
		}
		
		// Set the stack size back to the previous size.
		lua_settop(state, top);

		return 0;
	});

	return 0;
}

// ===================
// === Private API ===
// ===================
void DiscordNative::jsonToTable(lua_State* state, const nlohmann::json& data) {
	if (data.is_object()) {
		lua_createtable(state, 0, data.size());

		for (auto& [key, child] : data.items()) {
			jsonToTable(state, child);
			lua_setfield(state, -2, key.c_str());
		}
	}
	else if (data.is_array()) {
		lua_createtable(state, data.size(), 0);

		int index = 1;
		for (const auto& child : data) {
			jsonToTable(state, child);
			lua_rawseti(state, -2, index++);
		}
	}
	else if (data.is_string()) {
		lua_pushstring(state, data.get<std::string>().c_str());
	}
	else if (data.is_boolean()) {
		lua_pushboolean(state, data.get<bool>());
	}
	else if (data.is_number()) {
		lua_pushnumber(state, data.get<double>());
	}
	else if (data.is_null()) {
		lua_pushnil(state);
	}
}