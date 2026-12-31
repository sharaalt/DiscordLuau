/*
	@file ClassManager.hpp
	@author sharafzada
	@date 2026-12-31
	@brief Maps classes to refs.

	ClassManager simply maps each respective luau class to a reference ID. For example,
	Snowflake to a reference ID of 42. I created a seperate class instead of using ModuleManager
	as, I didn't want it to get too big and it wouldn't make sense to handle this kind of stuff 
	there.
*/

#ifndef CLASS_MANAGER_HPP
#define CLASS_MANAGER_HPP

#include <iostream>
#include <vector>
#include <memory>
#include <string>

#include <core/Utils/Types.hpp>

#include <luau/lualib.h>
#include <luau/lua.h>
#include <luau/luacode.h>

class ClassManager {
	public:
		ClassManager() = default;
		~ClassManager() = default;

		static void cacheClass(const std::string& className, const int& classId, const int& luaRef);
		static void removeClass(const std::string& className);
		static int searchClass(const std::string& className);
	private:
		inline static std::unordered_map<std::string, ClassCache> classes;
}; 

#endif // !CLASS_MANAGER_HPP