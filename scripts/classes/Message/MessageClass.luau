--[[
    @file MessageClass.luau
	@author sharafzada
	@date 2026-12-31
	@brief MessageEvent wrapper.

	The MessageClass simply wraps functions associated with messages
    like reply(). It's similar to Discord.js where they also have a
    dedictaed message class to abstract the discord API.
]]

-- External Modules
local Snowflake = require("../Snowflake/SnowflakeClass")

local MessageClass = setmetatable({}, { __index = Snowflake })
MessageClass.__index = MessageClass
MessageClass._classId = 2
MessageClass._eventName = "messageCreate"

function MessageClass.new()
	local self = setmetatable({}, MessageClass)

	return self
end

-- ==================
-- === Public API ===
-- ==================
function MessageClass:reply(message: string): () end

return MessageClass
