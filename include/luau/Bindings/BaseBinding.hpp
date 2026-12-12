/*
	@file BaseBinding.hpp
	@author sharafzada
	@date 2026-12-9
	@brief Base binding functions.

	Since all binding related files all have the same function registerBindings
	this class was made to make it easier to control. Instead of having to re-register
	registerBindings there can be 1 registration and multiple overrides saving a bit of time.
	This also happens to be a abstract class so it's not mean't nor possible to be initialized.
*/

#ifndef BASE_BINDING_HPP
#define BASE_BINDING_HPP

#include <iostream>
#include <vector>
#include <memory>

#include <core/Utils/Types.hpp>

#include <luau/lualib.h>
#include <luau/lua.h>
#include <luau/luacode.h>

class BaseBinding {
	public:
		virtual ~BaseBinding() = default;

		virtual void registerBindings(lua_State& state, LuauContext& context) = 0;
};

#endif // !BASE_BINDING_HPP
