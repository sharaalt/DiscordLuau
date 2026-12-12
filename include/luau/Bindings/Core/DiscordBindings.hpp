/*
	@file DiscordBindings.hpp
	@author sharafzada
	@date 2026-12-6
	@brief Luau bindings.

	Instead of having the DiscordClass handle all the gateway
	related actions it's broken down into 3 sub-classes. DiscordBindings
	is naturally responsible for binding the C++ native functions
	into luau C functions and that's it.
*/

#ifndef DISCORD_BINDINGS_HPP
#define DISCORD_BINDINGS_HPP

#include <iostream>
#include <vector>
#include <memory>

#include <core/Utils/Types.hpp>
#include <luau/Bindings/Utils/Message/MessageClass.hpp>
#include <luau/Bindings/Core/DiscordNative.hpp>
#include <luau/Bindings/BaseBinding.hpp>

#include <luau/lualib.h>
#include <luau/lua.h>
#include <luau/luacode.h>

class DiscordBindings : public BaseBinding {
	public:
		DiscordBindings() = default;

		void registerBindings(lua_State& _state, LuauContext& context);
};

#endif // !DISCORD_BINDINGS_HPP