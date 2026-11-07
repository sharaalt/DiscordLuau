#include <iostream>
#include <thread>

#include "Secrets.hpp"
#include "DiscordClient.hpp"
#include "luau/BackendManager.hpp"

int main() {
	lua_State* L = nullptr;

	asio::io_context context;	
	DiscordClient manager(context);

	LuauContext cntxt = manager.returnContext();
	BackendManager luauVm(&cntxt);

	luauVm.initialize();

	auto workGuard = asio::make_work_guard(context);

	std::thread networkThread([&context]() {
		context.run();
	});

	//manager.connect(token);
	
	workGuard.reset();
	networkThread.join();

	return 0;
}