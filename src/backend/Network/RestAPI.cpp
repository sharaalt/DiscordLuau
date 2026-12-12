#include <core/Networking/RestAPI.hpp>

RestAPI::RestAPI(const std::string& token, std::shared_ptr<HttpManager> manager) : _token(token), _manager(manager) {}

void RestAPI::post(const nlohmann::json& body, const std::string& endpoint) {
	// Create the headers.
	std::map<std::string, std::string> headers;
	
	// Set the authorization and content type.
	headers["Authorization"] = "Bot " + _token;
	headers["Content-Type"] = "application/json";

	// Lock the HTTP Manager
	auto lockedManager = _manager.get();
	lockedManager->request(http::verb::post, endpoint, body, headers);
}