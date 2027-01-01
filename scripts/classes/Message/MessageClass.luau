--[[
    @file MessageClass.luau
	@author sharafzada
	@date 2026-12-31
	@brief MessageEvent wrapper.

	The MessageClass simply wraps functions associated with messages
    like reply(). It's similar to Discord.js where they also have a
    dedictaed message class to abstract the discord API.
--]]

-- External Modules
local Snowflake = require("../Snowflake/SnowflakeClass")
local RestNative = __RestApiNative

local MessageClass = setmetatable({}, { __index = Snowflake })
MessageClass.__index = function(self, key)
	local value = rawget(MessageClass, key)
	if value ~= nil then
		return value
	end

	value = self._Snowflake[key]

	if type(value) == "function" then
		return function(_, ...)
			return value(self._Snowflake, ...)
		end
	end

	return value
end

MessageClass._classId = 2
MessageClass._eventName = "messageCreate"

function MessageClass.new(data)
	local self = setmetatable({}, MessageClass)

	-- Variables
	self._data = data

	-- Classes
	self._Snowflake = Snowflake.new(data)

	return self
end

-- ==================
-- === Public API ===
-- ==================
function MessageClass:reply(message: string): ()
	-- Create a new post request body.
	local postBody = {
		content = message,
	}

	-- Send the post request to the backend.
	RestNative.post("POST", postBody, `/api/v10/channels/{self._data.d.channel_id}/messages`)
end

function MessageClass:delete(): () end

function MessageClass:pin(): () end

function MessageClass:unPin(): () end

function MessageClass:isBot(): boolean?
	-- If theres not data return nil.
	if not self._data then
		print("No data exists.\n")
		return nil
	end

	-- Return the parameter.
	return self._data.d.author.bot
end

return MessageClass
