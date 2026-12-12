/*
	@file SnowflakeNative.hpp
	@author sharafzada
	@date 2026-12-9
	@brief Luau-C++ Communication.

	SnowflakeNative is simply the layer responsible for communication between
	luau and C++. When a luau function is executed it comes here to be evaluated
	and possibly where SnowflakeClass could be called.
*/

#ifndef SNOWFLAKE_NATIVE_HPP
#define SNOWFLAKE_NATIVE_HPP

#include <iostream>
#include <vector>
#include <memory>
#include <unordered_map>

#include <luau/Bindings/Utils/Snowflake/SnowflakeClass.hpp>
#include <core/Utils/Types.hpp>

#include <luau/lualib.h>
#include <luau/lua.h>
#include <luau/luacode.h>

class SnowflakeNative {
	public:
		SnowflakeNative() = default;

		static int index(lua_State* state);
		static int id(lua_State* state);
		static int createdAt(lua_State* state);
	private:
		inline const static std::unordered_map<std::string, lua_CFunction> methods = {
			{ "createdAt", SnowflakeNative::createdAt },
		};

		inline const static std::unordered_map<std::string, lua_CFunction> properties = {
			{ "id", SnowflakeNative::id },
		};
};

#endif // !SNOWFLAKE_NATIVE_HPP
