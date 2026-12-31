#ifndef TYPES_HPP
#define TYPES_HPP

#include <iostream>
#include <functional>
#include <memory>

#include <luau/lualib.h>
#include <luau/lua.h>
#include <luau/luacode.h>
#include <nlohmann/json.hpp>
#include <core/Utils/DebugLibrary.hpp>

class EventDispatcher;
class DiscordClient;
class RestAPI;

// Marcos
#define DEBUG_PRINT(message, ...) DebugLibrary::print(message, std::source_location::current() __VA_OPT__(,) __VA_ARGS__)
#define DEBUG_WARN(message, ...) DebugLibrary::warn(message, std::source_location::current() __VA_OPT__(,) __VA_ARGS__)
#define DEBUG_ERROR(message, ...) DebugLibrary::error(message, std::source_location::current() __VA_OPT__(,) __VA_ARGS__)

struct CallbackType {
	std::function<void(const nlohmann::json&)> callback;
	int callbackId;
	bool executeOnce;
};

struct IdentificationType {
	bool NotIdentified;
	bool Identifying;
	bool Identified;
};

struct ClassCache {
	std::string className;
	int classId;
	int refId;
};

struct HeartbeatType {
	bool HeartbeatActive = false;
	bool HeartbeatProcessing = false;
	bool HeartbeatScheduled = false;
};

struct LuauStateDeleter {
	void operator()(lua_State* state) const {
		if (state) {
			lua_close(state);
		}
	}
};

struct LuauContext {
	DiscordClient& discordClient;
	std::weak_ptr<RestAPI> RestAPI;
	std::weak_ptr<EventDispatcher> dispatcher;
};

#endif // TYPES_HPP