#include <luau/Bindings/Core/RestAPI/RestApiNative.hpp>

int RestApiNative::post(lua_State* state) {
	checkParams(state);
	request(state);

	return 0;
}

int RestApiNative::put(lua_State* state) {
	checkParams(state);
	request(state);

	return 0;
}

int RestApiNative::patch(lua_State* state) {
	checkParams(state);
	request(state);

	return 0;
}

int RestApiNative::get(lua_State* state) {
	checkParams(state);
	request(state);

	return 0;
}

int RestApiNative::delete_(lua_State* state) {
	checkParams(state);
	request(state);

	return 0;
}


void RestApiNative::checkParams(lua_State* state) {
	// Get the amount of params we took in.
	int params = lua_gettop(state);

	// If there isn't enough params throw and error.
	if (params != 3) {
		luaL_error(state, "[RestApiNativePost] - Not enough or too many parameters we're given.\n");
	}

	// Check the type of the 1st param.
	if (!lua_isstring(state, 1)) {
		luaL_error(state, "[RestApiNativeRequest] - First parameter of the function must be the request type.\n");
	}

	// Check the type of the 2nd param.
	if (!lua_istable(state, 2)) {
		luaL_error(state, "[RestApiNativePost] - Second parameter of the function must be the body table.\n");
	}

	// Check the type of the 3rd parameter.
	if (!lua_isstring(state, 3)) {
		luaL_error(state, "[RestApiNativeRequest] - Third parameter of the function must be the request type.\n");
	}
}

void RestApiNative::request(lua_State* state) {
	// Get the context and extract it.
	lua_getfield(state, LUA_REGISTRYINDEX, "LuauContext");
	auto* context = static_cast<LuauContext*>(lua_touserdata(state, -1));

	// Pop it from the stack.
	lua_pop(state, 1);

	// Get the API endpoint and request type.
	const std::string apiEndpoint = luaL_checkstring(state, 3);
	const std::string requestType = luaL_checkstring(state, 1);

	// Convert the request into a verb and the table into json.
	const http::verb convertedVerb = http::string_to_verb(requestType);
	const nlohmann::json object = RestApiNative::tableToJson(state, 2);

	// Lock the restAPI.
	auto lockedApi = context->RestAPI.lock();

	if (lockedApi == nullptr) {
		DEBUG_ERROR("Rest API pointer cannot be a nullptr.");
	}

	// Switch through the converted verb.
	switch (convertedVerb) {
		default: {
			luaL_error(state, "[RestApiNativeRequest] - Converted verb is not a valid request type.\n");
			break;
		}

		case http::verb::post: {
			lockedApi->post(object, apiEndpoint);
			break;
		}

		case http::verb::put: {
			lockedApi->put(object, apiEndpoint);
			break;
		}

		case http::verb::get: {
			lockedApi->get(object, apiEndpoint);
			break;
		}

		case http::verb::patch: {
			lockedApi->patch(object, apiEndpoint);			
			break;
		}

		case http::verb::delete_: {
			lockedApi->delete_(object, apiEndpoint);
			break;
		}
	}
}

nlohmann::json RestApiNative::tableToJson(lua_State* state, int index) {
	// Create a new data object and make the index absolute.
	nlohmann::json data;
	index = lua_absindex(state, index);

	lua_pushnil(state);

	// Check the type of the index.
	if (!lua_istable(state, index)) {
		luaL_error(state, "[RestApiNativeTableToJson] - Index must be a table.\n");
	}

	// Iterate through the table.
	while (lua_next(state, index) != 0) {
		// Get the type of the value.
		int valueType = lua_type(state, -1);

		// If the type of the key is not string dump it.
		if (lua_type(state, -2) != LUA_TSTRING) {
			luaL_error(state, "[RestApiNativeTableToJson] - The key value must be a string.\n");
		}

		// Swtich through the type of the value.
		switch (valueType) {
			case LUA_TSTRING: {
				const std::string key = lua_tostring(state, -2);
				const std::string value = lua_tostring(state, -1);

				data[key] = value;
				lua_pop(state, 1);
				break;
			}

			case LUA_TNUMBER: {
				const std::string key = lua_tostring(state, -2);
				const double value = lua_tonumber(state, -1);

				data[key] = value;
				lua_pop(state, 1);
				break;
			}

			case LUA_TBOOLEAN: {
				const std::string key = lua_tostring(state, -2);
				const bool value = lua_toboolean(state, -1);

				data[key] = value;
				lua_pop(state, 1);
				break;
			}

			case LUA_TTABLE: {
				const std::string key = lua_tostring(state, -2);

				data[key] = tableToJson(state, -1);
				lua_pop(state, 1);
				break;
			}
		}
	}

	// Return the data object.
	return data;
}