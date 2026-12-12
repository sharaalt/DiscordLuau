#include <iostream>
#include <thread>

#include "Secrets.hpp"
#include "core/Networking/DiscordClient.hpp"
#include "luau/BackendManager.hpp"

int main() {
	asio::io_context context;	
	DiscordClient manager(context);

	std::shared_ptr<LuauContext> cntxt = std::make_shared<LuauContext>(manager.returnContext());
	BackendManager luauVm(cntxt);

	luauVm.initialize();

	auto workGuard = asio::make_work_guard(context);

	std::thread networkThread([&context]() {
		context.run();
	});
	
	workGuard.reset();
	networkThread.join();

	return 0;
}