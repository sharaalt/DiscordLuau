#include <core/Networking/RestAPI.hpp>

RestAPI::RestAPI(const std::string& token, std::shared_ptr<HttpManager> manager) : _token(token), _manager(manager) {}

void RestAPI::post(const nlohmann::json& body, const std::string& endpoint) {
	request(http::verb::post, body, endpoint);
}

void RestAPI::get(const nlohmann::json& body, const std::string& endpoint) {
	request(http::verb::get, body, endpoint);
}

void RestAPI::put(const nlohmann::json& body, const std::string& endpoint) {
	request(http::verb::put, body, endpoint);
}

void RestAPI::patch(const nlohmann::json& body, const std::string& endpoint) {
	request(http::verb::patch, body, endpoint);
}

void RestAPI::delete_(const nlohmann::json& body, const std::string& endpoint) {
	request(http::verb::delete_, body, endpoint);
}

void RestAPI::request(http::verb method, const nlohmann::json& data, const std::string& endpoint) {
	const auto headers = createHeaders();

	_manager->request(method, data, endpoint, headers);
}

std::map<std::string, std::string> RestAPI::createHeaders() const {
	return {
		{ "Authorization", "Bot " + _token },
		{ "Content-Type", "application/json" }
	};
}