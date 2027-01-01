--[[
	@file SnowflakeClass.luau
	@author sharafzada
	@date 2026-12-31
	@brief The most basic component.

	The Snowflake the the most basic component of all. Pretty much
    every class inherits from it i.e. Message, BaseInteraction, etc.
    It's job is simply to provide additional functions for the basic 
    "snowflake" provided in almost all discord requests.
]]

local SnowflakeClass = {}
SnowflakeClass.__index = SnowflakeClass
SnowflakeClass._classId = 1

function SnowflakeClass.new(data)
	local self = setmetatable({}, SnowflakeClass)

	-- Variables
	self._data = data

	return self
end

-- ==================
-- === Public API ===
-- ==================
function SnowflakeClass:getId() end

function SnowflakeClass:getCreatedAt()
	print("NOW!")
end

return SnowflakeClass
