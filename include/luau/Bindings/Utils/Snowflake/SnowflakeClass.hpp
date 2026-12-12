/*
	@file SnowflakeClass.hpp
	@author sharafzada
	@date 2026-12-9
	@brief Base abstract class.

	Similar to discord.js or discordia Snowflakes are the basics
	of all classes. The snowflake class contains common data 
	objects between classes and has them as one class for easy access.
	This includes: Snowflake ID, and created at. Suprisingly, the MessageClass
	came before this abstract snowflake class.
*/

#ifndef SNOWFLAKE_CLASS_HPP
#define SNOWFLAKE_CLASS_HPP

#include <iostream>
#include <vector>
#include <memory>
#include <chrono>
#include <format>

#include <core/Utils/Types.hpp>
#include <nlohmann/json.hpp>

#include <luau/lualib.h>
#include <luau/lua.h>
#include <luau/luacode.h>

class SnowflakeClass {
	public:
		SnowflakeClass(const nlohmann::json& data);

		const std::string getId();
		const std::string getCreatedAt();
	private:
		const nlohmann::json& _data;
};

#endif // !SNOWFLAKE_CLASS_HPP
