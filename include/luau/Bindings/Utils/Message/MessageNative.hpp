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
#include <unordered_map>
#include <vector>

#include <luau/Bindings/Utils/Message/MessageClass.hpp>
#include <Types.hpp>

#include <luau/lualib.h>
#include <luau/lua.h>
#include <luau/luacode.h>

class MessageNative {
	public:
		MessageNative() = default;

		static int index(lua_State* state);
		static int reply(lua_State* state);
		static int isBot(lua_State* state);
	private:
		inline const static std::unordered_map<std::string, lua_CFunction> methods = {
			{ "reply", MessageNative::reply },
		};

		inline const static std::unordered_map<std::string, lua_CFunction> properties = {
			{ "isBot", MessageNative::isBot },
		};

		inline const static std::vector<std::string> inheritedMethods = { "id" };
};

#endif // !MESSAGE_NATIVE_HPP
