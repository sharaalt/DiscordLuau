/*
	@file DiscordClient.hpp
	@author sharafzada
	@date 2026-10-31
	@brief Handles high level networking.

	The DiscordClient ties all the network classes together i.e. MessageRouter,
	NetworkManager, etc and uses a unified class to manage all of them. This 
	acts as the final connection before exposing to the API to the luau side.
	
	@note Could use refactoring/decoupling it's a bit beefy for my liking.
*/

#ifndef DISCORD_CLIENT_HPP
#define DISCORD_CLIENT_HPP

#include <memory>

#include <core/Utils/EventDispatcher.hpp>
#include <core/Networking/RestAPI.hpp>
#include <core/Networking/NetworkManager.hpp>
#include <core/Utils/MessageRouter.hpp>

class DiscordClient {
	public:
		DiscordClient(asio::io_context& context);

		void connect(const std::string& token, const int& intents);
		void disconnect();

		LuauContext returnContext();
	private:
		// Private Funcs
		void initalize();
		void identify();
		void startHeartbeat();
		void scheduleAckTimer();
		void scheduleHeartbeat();
		void sendHeartbeat();
		void handleDisconnect();
		void reconnect();

		// Gateway Data
		const std::string httpHost = "discord.com";
		const std::string host = "gateway.discord.gg";
		const std::string port = "443";
		const std::string path = "/?v=10&encoding=json";
		
		// Variables
		asio::io_context& _context;
		asio::strand<asio::io_context::executor_type> _strand;
		asio::steady_timer _timer;
		asio::steady_timer _ackTimer;
		std::string _token;
		int _intents;

		int _heartbeatInterval;
		int _sequenceNumber = NULL;
		bool identified = false;
		bool reconnecting = false;
		std::map<std::string, std::string> eventMap = {
			{ "READY", "ready" },
			{ "MESSAGE_CREATE", "messageCreate" },
			{ "GUILD_CREATE", "guildCreate" },
		};

		HeartbeatType heartbeatType;

		// Dependencies
		std::shared_ptr<EventDispatcher> _dispatcher = std::make_shared<EventDispatcher>();
		std::shared_ptr<HttpManager> _httpManager = std::make_shared<HttpManager>(_context, httpHost);
		std::shared_ptr<RestAPI> _restApi;
		MessageRouter _messageRouter;
		NetworkManager _networkManager;
};

#endif // DISCORD_CLIENT_HPP
