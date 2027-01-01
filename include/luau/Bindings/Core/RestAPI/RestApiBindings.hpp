/*
	@file RestApiBindings.hpp
	@author sharafzada
	@date 2026-12-31
	@brief Luau bindings.

	RestApiBindings simply wraps the C++ Rest API functions to the luau side.
	It allows for the luau side to access the exposed Rest API and call functions
	like Post.
*/

#ifndef REST_API_BINDINGS_HPP
#define REST_API_BINDINGS_HPP

#include <iostream>
#include <vector>
#include <memory>

#include <core/Utils/Types.hpp>
#include <luau/Bindings/Core/RestAPI/RestApiNative.hpp>
#include <luau/Bindings/BaseBinding.hpp>

#include <luau/lualib.h>
#include <luau/lua.h>
#include <luau/luacode.h>

class RestApiBindings : public BaseBinding {
	public:
		RestApiBindings() = default;
		void registerBindings(lua_State& _state, LuauContext& context);
};

#endif // !REST_API_BINDINGS_HPP
