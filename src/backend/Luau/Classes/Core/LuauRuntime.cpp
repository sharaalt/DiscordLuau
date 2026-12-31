#include <luau/LuauRuntime.hpp>

LuauRuntime::LuauRuntime(lua_State& state) : _state(state) {}

bool LuauRuntime::executeBytecode(std::vector<char> bytecode, const char* chunkName) {
	// If the vector is empty there's no point in executing empty bytecode.
	if (bytecode.empty()) {
		DEBUG_WARN("Cannot execute empty bytecode.");
		return false;
	}

	// If the loaded bytecode is not LUA_OK that means an error has occured.
	if (luau_load(&_state, chunkName, bytecode.data(), bytecode.size(), 0) != LUA_OK) {
		// Extract the error message.
		const char* errorMessage = lua_tostring(&_state, -1);

		// If the error is a nullptr theres nothing to print.
		if (errorMessage == nullptr) {
			DEBUG_ERROR("An error occured, however no error message was extracted.");
			return false;
		}

		// Return and throw the error message.
		DEBUG_WARN("An error occured while loading bytecode: {}", errorMessage);
		lua_error(&_state);

		lua_pop(&_state, 1);

		return false;
	};

	// If the pcall function doesn't return LUA_OK an error has occured.
	if (lua_pcall(&_state, 0, 1, 0) != LUA_OK) {
		// Extract the error message.
		const char* errorMessage = lua_tostring(&_state, -1);
		lua_pop(&_state, 1);

		// If the error is a nullptr theres nothing to print.
		if (errorMessage == nullptr) {
			DEBUG_ERROR("An error occured, however no error message was extracted.");
			return false;
		}

		// Return and throw the error message.
		DEBUG_WARN("An error occured while executing bytecode: {}", errorMessage);
		lua_error(&_state);

		return false;
	}

	// Check if the returned value is a table.
	if (lua_istable(&_state, 2)) {
		// Retrive the classId field if it has one.
		lua_getfield(&_state, 2, "_classId");

		// Retrive the className if it has one.
		lua_getfield(&_state, 2, "_eventName");

		// Check if the classId is a number.
		if (lua_isnumber(&_state, 3)) {
			// Convert it to an integer.
			const int classId = lua_tointeger(&_state, 3);
			
			// Check if the className is a string.
			if (lua_isstring(&_state, 4)) {
				// Retrive the string then ref the class table.
				const std::string className = luaL_checkstring(&_state, 4);
				const int ref = lua_ref(&_state, 2);

				// Cache the class.
				ClassManager::cacheClass(className, classId, ref);
			}
		}

		// Pop the classId and className.
		lua_pop(&_state, 2);
	}

	DEBUG_PRINT("Sucessfully executed bytecode.");

	return true;
}