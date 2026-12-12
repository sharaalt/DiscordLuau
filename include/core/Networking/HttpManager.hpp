/*
	@file HttpManger.hpp
	@author sharafzada
	@date 2026-11-13
	@brief Handles HTTP requests.

	The HttpManager class handles HTTP interactions with the
	Discord Gateway. It does NOT handle the actual gateway logic
	it only provide HTTP API requests i.e. GET, PUT, PATCH, etc.
*/

#ifndef HTTP_MANAGER_HPP
#define HTTP_MANAGER_HPP

#include <iostream>
#include <string>
#include <functional>
#include <map>
#include <memory>

#include <nlohmann/json.hpp>
#include <boost/asio/connect.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>
#include <boost/beast.hpp>
#include <boost/beast/ssl.hpp>
#include <boost/beast/websocket.hpp>

#include <core/Utils/Types.hpp>

namespace asio = boost::asio;
namespace beast = boost::beast;
namespace websocket = beast::websocket;
namespace http = beast::http;

using tcp = asio::ip::tcp;

class HttpManager : public std::enable_shared_from_this<HttpManager> {
	public:
		HttpManager(asio::io_context& context, const std::string& host);

		// Lifecycle Functions
		void connect();
		void close();

		// HTTP Functions
		void request(http::verb type, const std::string& target, const nlohmann::json& data, const std::map<std::string, std::string>& headers);

		bool isInitialized() const;
	private:
		// Private Functions
		void resolve();
		void tcpConnection(asio::ip::tcp::resolver::results_type& results);
		void tlsHandshake();

		// Variables
		bool initialized = false;

		asio::ssl::context sslContext;
		tcp::resolver _resolver;
		asio::io_context& _context;

		beast::flat_buffer buffer;
		beast::ssl_stream<beast::tcp_stream> _stream;

		// HTTP Params
		std::string _host;
};

#endif // HTTP_MANAGER_HPP