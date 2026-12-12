#include <luau/BindingManager.hpp>

BindingManager::BindingManager(lua_State& state, std::weak_ptr<LuauContext> _context) : _state(state), context(_context) {}

void BindingManager::registerBindings() {
	// Lock the context.
	auto cntxt = context.lock();
	auto lockedcntxt = cntxt.get();

	// Register bindings with the locked context.
	snowflakeNative.registerBindings(_state, *lockedcntxt);
	discordNative.registerBindings(_state, *lockedcntxt);
	messageNative.registerBindings(_state, *lockedcntxt);

	// Print a success message.
	DEBUG_PRINT("Sucessfully registered bindings.");
	return;
}

void BindingManager::registerFunction(const char* funcName, lua_CFunction func) {
	// Get the global by the funcname than pop it from the stack.
	int funcExists = lua_getglobal(&_state, funcName);
	lua_pop(&_state, 1);

	// If the global is assigned don't overwrite it.
	if (funcExists != LUA_TNIL) {
		DEBUG_WARN("Global already exists with the name: {}", funcName);
		return;
	}

	// Push a new function and set the global.
	lua_pushcfunction(&_state, func, funcName);
	lua_setglobal(&_state, funcName);

	// Print a success messsage than return.
	DEBUG_PRINT("Assigned a new global func with the name: {}", funcName);
	return;
}

void BindingManager::registerLibrary(const char* libName) {}

void BindingManager::registerMetatableDtor(const int& metatableTag, lua_Destructor& callback) {
	lua_setuserdatadtor(&_state, metatableTag, callback);
};

bool BindingManager::isInitialized() const {
	return initialized;
}