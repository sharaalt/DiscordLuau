#include <luau/Bindings/Utils/MessageNative.hpp>

int MessageNative::reply(lua_State* state) {
	auto* staticData = static_cast<std::shared_ptr<MessageClass>*>(lua_touserdata(state, -1));
	auto baseMessage = staticData->get();

	baseMessage->helloWorld();

	return 1;
}