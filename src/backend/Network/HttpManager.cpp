#include <core/Networking/HttpManager.hpp>

HttpManager::HttpManager(asio::io_context& context, const std::string& host): _context(context), sslContext(asio::ssl::context::tls_client), _resolver(context), _stream(context, sslContext), _host(host) {
	// Sets default SSL verification method and default paths.
	sslContext.set_verify_mode(asio::ssl::verify_peer);
	sslContext.set_default_verify_paths();
}

// ===================
// === Public API ====
// ===================
void HttpManager::connect() {
	// If the manager is already initialized return.
	if (initialized) {
		DEBUG_WARN("Manager already initialized.");
		return;
	}

	// Begin the connection process.
	resolve();
}

void HttpManager::close() {
	// If the manager isn't initialized don't shutdown.
	if (!initialized) {
		DEBUG_WARN("Cannot shutdown if the manager isn't initalized.");
		return;
	}
}

void HttpManager::request(http::verb type, const std::string& target, const nlohmann::json& data, const std::map<std::string, std::string>& headers) {
	// If the manager isn't initiliazed we can't send any requests.
	if (!initialized) {
		DEBUG_WARN("Cannot send requests if the manager isn't initialized.");
		return;
	}

	// Create a new HTTP request and set the host.
	std::shared_ptr<http::request<http::string_body>> req = std::make_shared<http::request<http::string_body>>(type, target, 11);
	req->set(beast::http::field::host, _host);

	// Set the headers.
	for (const auto& [name, value] : headers) {
		req->set(name, value);
	}

	// Set the request values and prepare the payload.
	req->body() = data.dump();
	req->prepare_payload();

	// Write the data to the host.
	beast::http::async_write(_stream, *req, [req](boost::system::error_code ec, std::size_t) {
		// Check for any errors that occur.
		if (ec) {
			DEBUG_WARN("An error occured while writing HTTP request: {}", ec.message());
			return;
		}
	});

	// Setup a HTTP response object.
	std::shared_ptr<http::response<http::string_body>> res = std::make_shared<http::response<http::string_body>>();

	// Read the response data.
	beast::http::async_read(_stream, buffer, *res, [res](boost::system::error_code ec, std::size_t) {
		DEBUG_PRINT("Result: {}", res->reason());
		DEBUG_PRINT("Body: {}", res->body());
	});
};

bool HttpManager::isInitialized() const {
	return initialized;
}

// ===================
// === Private API ===
// ===================
void HttpManager::resolve() {
	// Retrive a shared ptr to the class.
	auto sharedPtr = shared_from_this();

	// Perform a DNS lookup on the host.
	_resolver.async_resolve(_host, "443", [sharedPtr](boost::system::error_code ec, tcp::resolver::results_type results) {
		// If an error occurs return nothing.
		if (ec) {
			DEBUG_WARN("An error occured while resolving host: {}", ec.message());
			return;
		}

		sharedPtr->tcpConnection(results);
	});
}

void HttpManager::tcpConnection(asio::ip::tcp::resolver::results_type& results) {
	// Retrive a shared ptr to the class.
	auto sharedPtr = shared_from_this();

	// Establish a TCP connection.
	beast::get_lowest_layer(_stream).async_connect(results, [sharedPtr](boost::system::error_code ec, tcp::endpoint) {
		// If an error occurs return.
		if (ec) {
			DEBUG_WARN("An error occured while establishing TCP connection: {}", ec.message());
			return;
		}

		sharedPtr->tlsHandshake();
	});
}

void HttpManager::tlsHandshake() {
	// Retrive a shared ptr to the class.
	auto sharedPtr = shared_from_this();

	// Secures the TCP connection with TLS.
	_stream.async_handshake(asio::ssl::stream_base::client, [sharedPtr](boost::system::error_code ec) {
		// If an error occurs throw it.
		if (ec) {
			DEBUG_WARN("An error occured while securing TCP with TLS: {}", ec.message());
			return;
		}
		
		sharedPtr->initialized = true;
		DEBUG_PRINT("Connection successfully established.");
	});
};