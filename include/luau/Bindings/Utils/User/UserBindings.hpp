/*
	@file UserBindings.hpp
	@author sharafzada
	@date 2026-12-12
	@brief Luau bindings.

	UserBindings simply just binds the C++ functions to luau C functions
	nothing special about this.
*/

#ifndef USER_BINDINGS_HPP
#define USER_BINDINGS_HPP

#include <iostream>
#include <vector>
#include <memory>

#include <luau/Bindings/Utils/User/UserNative.hpp>
#include <luau/Bindings/BaseBinding.hpp>
#include <core/Utils/Types.hpp>

#include <luau/lualib.h>
#include <luau/lua.h>
#include <luau/luacode.h>

class UserBindings : public BaseBinding {
	public:
		UserBindings() = default;

		void registerBindings(lua_State& state, LuauContext& context);
};

#endif // !USER_BINDINGS_HPP
