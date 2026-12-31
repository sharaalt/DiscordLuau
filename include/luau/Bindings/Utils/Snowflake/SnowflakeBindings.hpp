/*
	@file SnowflakeBindings.hpp
	@author sharafzada
	@date 2026-12-9
	@brief Luau bindings.

	SnowflakeBindings simply just binds lua C-API functions to
	the luau backend that's about it.
*/

#ifndef SNOWFLAKE_BINDINGS_HPP
#define SNOWFLAKE_BINDINGS_HPP

#include <iostream>
#include <vector>
#include <memory>

#include <luau/Bindings/Utils/Snowflake/SnowflakeNative.hpp>
#include <luau/Bindings/BaseBinding.hpp>
#include <core/Utils/Types.hpp>

#include <luau/lualib.h>
#include <luau/lua.h>
#include <luau/luacode.h>

class SnowflakeBindings : public BaseBinding {
	public:
		SnowflakeBindings() = default;

		void registerBindings(lua_State& state, LuauContext& context);
};

#endif // !SNOWFLAKE_BINDINGS_HPP
