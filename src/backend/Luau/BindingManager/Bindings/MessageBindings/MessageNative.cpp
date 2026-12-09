#include <luau/Bindings/Utils/MessageNative.hpp>

int MessageNative::reply(lua_State* state) {
	// If theres not 2 variables passed (self and message) throw an err.
	if (lua_gettop(state) != 2) {
		luaL_error(state, "[MessageNativeReply] - 2 variables must be passed.\n");
		return 0;
	}

	// Retrive the shared pointer pointer and "get" it.
	auto* staticData = static_cast<std::shared_ptr<MessageClass>*>(lua_touserdata(state, 1));
	auto baseMessage = staticData->get();

	// Check and retrive the string value.
	std::string message = luaL_checkstring(state, 2);

	baseMessage->reply(message);

	return 1;
}

int MessageNative::isBot(lua_State* state) {
	// Retrive the shared pointer pointer and "get" it.
	auto* staticData = static_cast<std::shared_ptr<MessageClass>*>(lua_touserdata(state, -1));
	auto baseMessage = staticData->get();

	const bool isBot = baseMessage->isBot();
	lua_pushboolean(state, isBot);

	std::cout << "IsBot?: " << isBot << '\n';

	return 1;
}