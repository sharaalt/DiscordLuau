/*
	@file DebugLibrary.hpp
	@author sharafzada
	@date 2026-12-11
	@brief Provides additional dedbug functionality.

	The Debug Library class just provides simple functions like "print",
	"error", etc. It also provides colour using ANSI to messages as well 
	just to make the debug terminal a bit less depressing :-)
*/

#ifndef DEBUG_LIBRARY_HPP
#define DEBUG_LIBRARY_HPP

#include <iostream>
#include <format>
#include <source_location>
#include <filesystem>
#include <utility>	

class DebugLibrary {
	public:
		template <typename... Args>
		static void print(const char* message, const std::source_location location = std::source_location::current(), const Args... args) {
			std::cout << "[" << std::filesystem::path(location.file_name()).lexically_normal().filename().string() << "] - " << std::vformat(message, std::make_format_args(args...)) << '\n';
		};
		
		template <typename... Args>
		static void warn(const char* message, const std::source_location location = std::source_location::current(), const Args... args) {
			std::cout << "\033[1;33m[" << std::filesystem::path(location.file_name()).lexically_normal().filename().string() << "] - " << std::vformat(message, std::make_format_args(args...)) << "\033[0m\n";
		};
		
		template <typename... Args>
		static void error(const char* message, const std::source_location location = std::source_location::current(), const Args... args) {
			std::cerr << "\033[1;31m[" << std::filesystem::path(location.file_name()).lexically_normal().filename().string() << "] - " << std::vformat(message, std::make_format_args(args...)) << "\033[0m\n";
			std::abort();
		};
};

#endif // !DEBUG_LIBRARY_HPP
