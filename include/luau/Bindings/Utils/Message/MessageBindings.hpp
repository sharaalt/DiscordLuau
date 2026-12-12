/*
	@file MessageBindings.hpp
	@author sharafzada
	@date 2026-12-6
	@brief Luau bindings.

	Instead of having MessageClass do everything it's broken down
	into different classes. MessageBindings is only responsible 
	for binding C++ functions to luau i.e. reply().
*/

#ifndef MESSAGE_BINDINGS_HPP
#define MESSAGE_BINDINGS_HPP

#include <iostream>
#include <vector>
#include <memory>

#include <luau/Bindings/Utils/Message/MessageNative.hpp>
#include <luau/Bindings/BaseBinding.hpp>
#include <core/Utils/Types.hpp>

#include <luau/lualib.h>
#include <luau/lua.h>
#include <luau/luacode.h>

class MessageBindings : public BaseBinding {
	public:
		MessageBindings() = default;

		void registerBindings(lua_State& _state, LuauContext& context);
	private:
		MessageNative _native;
};

#endif // !MESSAGE_BINDINGS_HPP
