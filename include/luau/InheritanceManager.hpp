/*
	@filename InheritanceManager.hpp
	@author sharafzada
	@data 2026-12-12
	@brief Managers luau class inheritance.

	Instead of having the native headers manage inheritance it is instead
	pushed onto this class. InheritancManager has a map of all the luau classes,
	there properties, methods, etc and is responsible for searching and invoking them.
*/

#ifndef INHERITANCE_MANAGER_HPP
#define INHERITANCE_MANAGER_HPP

#include <iostream>
#include <unordered_map>
#include <optional>

#include <core/Utils/Types.hpp>
#include <luau/Bindings/Utils/User/UserNative.hpp>
//#include <luau/Bindings/Utils/Message/MessageNative.hpp>
#include <luau/Bindings/Utils/Snowflake/SnowflakeNative.hpp>

#include <luau/lualib.h>
#include <luau/lua.h>
#include <luau/luacode.h>

class InheritanceManager {
	public:
		InheritanceManager() = default;	

		static int searchCache(const int& classId, lua_State& state, const std::string& functionName);
	private:
		static int searchFunction(const int& classId, lua_State& state, const std::string& functionName);
		static int searchProperty(const int& classId, lua_State& state, const std::string& propertyName);
};

#endif // !INHERITANCE_MANAGER_HPP
