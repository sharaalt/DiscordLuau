/*
	@file RestAPI.hpp
	@author sharafzada
	@date 2026-12-8
	@brief Handles HTTP reqeusts.

	The Rest API class acts as a facade by providing wrapper functions for common
	HTTP request types. For example, POST, PUT, PATCH, DELETE, etc however these are
	all targeted at the discord API only. The Rest API acts as a facade to the HTTP manager
	and also keeps code clean as only the data needs to be structued instead of the entire
	request in a function.
*/

#ifndef REST_API_HPP
#define REST_API_HPP

#include <iostream>
#include <memory>

#include <nlohmann/json.hpp>

#include <core/Networking/HttpManager.hpp>

class RestAPI {
	public:
		RestAPI(const std::string& token, std::shared_ptr<HttpManager> manager);

		void post(const nlohmann::json& body, const std::string& endpoint);
	private:
		// Depedencies
		std::shared_ptr<HttpManager> _manager;

		// Variables
		const std::string& _token;
};

#endif // !REST_API_HPP
