/*
	@file DiscordNative.hpp
	@author sharafzada
	@date 2026-12-6
	@brief Luau-C++ communcation.

	Instead of having the DiscordClass handle all the gateway
	related actions it's broken down into 3 sub-classes. DiscordNative
	is responsible for communication between luau and C++ only and
	nothing else.
*/

#ifndef DISCORD_NATIVE_HPP
#define DISCORD_NATIVE_HPP

#include <iostream>
#include <vector>
#include <memory>
#include <unordered_map>

#include <core/Utils/Types.hpp>
#include <core/Networking/DiscordClient.hpp>
#include <core/Utils/EventDispatcher.hpp>
#include <luau/ClassManager.hpp>
#include <luau/Bindings/Utils/Message/MessageClass.hpp>

#include <luau/lualib.h>
#include <luau/lua.h>
#include <luau/luacode.h>

class DiscordNative {
	public:
		static int connect(lua_State* state);
		static int disconnect(lua_State* state);
		static int on(lua_State* state);
	private:
		static void jsonToTable(lua_State* state, const nlohmann::json& data);
};

#endif // !DISCORD_NATIVE_HPP
