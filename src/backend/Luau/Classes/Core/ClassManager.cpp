#include <luau/ClassManager.hpp>

void ClassManager::cacheClass(const std::string& className, const int& classId, const int& luaRef) {
	// Check if the class is cached.
	for (const auto& [key, value] : classes) {
		// If so return a warning.
		if (key == className) {
			DEBUG_WARN("Class already cached with a ref.");
			return;
		}
	}

	// Create a new classObj.
	ClassCache classObj{ className, classId, luaRef };

	// Emplace and print success.
	classes.emplace(className, std::move(classObj));
	DEBUG_PRINT("Successfully added {} to the class cache.", className);
}

void ClassManager::removeClass(const std::string& className) {
	// Check if the class is cached.
	for (const auto& [key, value] : classes) {
		// If it does delete it.
		if (key == className) {
			classes.erase(key);
			DEBUG_WARN("{} has been removed it will no longer be accessible.", className);
			return;
		} else {
			DEBUG_WARN("Class with name {} is not cached.", className);
		}
	}
}

int ClassManager::searchClass(const std::string& className) {
	// Check if the class is cahced.
	auto classObj = classes.find(className);

	if (classObj != classes.end()) {
		DEBUG_PRINT("refId: {}", classObj->second.refId);
		return classObj->second.refId;
	}

	// If not return LUA_NOREF.
	return LUA_NOREF;
}