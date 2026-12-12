/*
	@file MessageClass.hpp
	@author sharafzada
	@date 2026-12-5
	@brief JSON response wrapper.

	Instead of handing back the raw JSON response from the
	DiscordClient when an event occurs i.e. MESSAGE_CREATE
	we return this wrapper class to the luau side.
*/

#ifndef MESSAGE_CLASS_HPP
#define MESSAGE_CLASS_HPP

#include <iostream>
#include <vector>
#include <memory>

#include <luau/Bindings/Utils/Snowflake/SnowflakeClass.hpp>
#include <core/Networking/RestAPI.hpp>
#include <core/Utils/Types.hpp>

#include <luau/lualib.h>
#include <luau/lua.h>
#include <luau/luacode.h>

class MessageClass : public SnowflakeClass {
	public:
		MessageClass(const nlohmann::json& data, std::weak_ptr<RestAPI> restApi);

		void reply(std::string& message);
		bool isBot() const;
	private:
		// Dependencies
		std::weak_ptr<RestAPI> _restApi;

		// Variables
		const nlohmann::json& _data;
};

#endif // !MESSAGE_CLASS_HPP
