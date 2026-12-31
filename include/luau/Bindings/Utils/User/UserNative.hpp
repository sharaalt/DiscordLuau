/*
	@file UserNative.hpp
	@author sharafzada
	@date 2026-12-12
	@brief Luau-C++ communication.

	UserNative links the luau functions to the underlying C++ class which
	in this case is UserClass.hpp.
*/

#ifndef USER_NATIVE_HPP
#define USER_NATIVE_HPP

#include <iostream>
#include <vector>
#include <memory>
#include <unordered_map>

#include <luau/Bindings/Utils/User/UserClass.hpp>
#include <core/Utils/Types.hpp>

#include <luau/lualib.h>
#include <luau/lua.h>
#include <luau/luacode.h>

class UserNative {
	public:
		UserNative() = default;

		static void index(lua_State* state);
	private:
};

#endif // USER_NATIVE_HPP
