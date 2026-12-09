/*
	@file MessageNative.hpp
	@author sharafzada
	@date 2026-12-6
	@brief Luau-C++ communication.

	Instead of having MessageClass do everything it's broken down
	into different classes. MessageNative is responsible for 
	handling the Luau-C++ communication.
*/

#ifndef MESSAGE_NATIVE_HPP
#define MESSAGE_NATIVE_HPP

#include <iostream>
#include <vector>
#include <memory>

#include <luau/Bindings/Utils/MessageClass.hpp>
#include <Types.hpp>

#include <luau/lualib.h>
#include <luau/lua.h>
#include <luau/luacode.h>

class MessageNative {
	public:
		MessageNative() = default;

		static int reply(lua_State* state);
		static int isBot(lua_State* state);
};

#endif // !MESSAGE_NATIVE_HPP
