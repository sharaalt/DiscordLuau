/*
	@file RestApiNative.hpp
	@author sharafzada
	@date 2026-12-31
	@brief Luau-C++ communcation.

	RestApiNative allows for communication between the luau side to the C++ 
	networking side. It exposes the RestAPI class and its respective functions
	allowing them to be called on the luau side.
*/

#ifndef REST_API_NATIVE_HPP
#define REST_API_NATIVE_HPP

#include <iostream>
#include <memory>

#include <core/Utils/Types.hpp>
#include <core/Networking/RestAPI.hpp>

#include <luau/lualib.h>
#include <luau/lua.h>
#include <luau/luacode.h>

class RestApiNative {
	public:
		static int post(lua_State* state);
		static int put(lua_State* state);
		static int patch(lua_State* state);
		static int get(lua_State* state);
		static int delete_(lua_State* state);

	private:
		static void checkParams(lua_State* state);
		static void request(lua_State* state);
		static nlohmann::json tableToJson(lua_State* state, int index);
};

#endif // !REST_API_NATIVE_HPP
