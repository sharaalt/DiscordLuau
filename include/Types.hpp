#ifndef TYPES_HPP
#define TYPES_HPP

#include <iostream>
#include <functional>
#include <memory>

#include <luau/lualib.h>
#include <luau/lua.h>
#include <luau/luacode.h>
#include <nlohmann/json.hpp>

class EventDispatcher;
class DiscordClient;
class RestAPI;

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