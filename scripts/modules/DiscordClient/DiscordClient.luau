--[[
	@file DiscordClient.luau
	@author sharafzada
	@date 2026-11-07
	@brief Handles basic client creation.

	The DiscordClient handles basic client creation and communicates
	with the C++ networking layer directly. It does NOT handle the 
	networking it only acts as a low-level script between the C++
	layer and luau layer.
]]

-- Internal Modules
local Types = require("./Types")

local native: Types.__DiscordNative = __DiscordNative
local Discord = {}
Discord.__index = Discord

--[[
	Set's the intents of the bot.

	```luau
		local DiscordClient = require("./modules/DiscordClient/DiscordClient")
		local intents = require("./modules/DiscordClient/IntentsValues")

		local intent = intents.Guilds + intents.MessageContent + intents.GuildMessages

		DiscordClient:setIntents(intent)
	```

	@param intent number -- The intent number you want to set.
	@return void
]]
function Discord:setIntents(intent: number): ()
	if typeof(intent) ~= "number" then
		print("[DiscordClientLuau] - Type of intent must be a number.\n")
		return
	end

	if self.intents then
		self.intents = self.intents + intent
	else
		self.intents = intent
	end

	print(self.intents)
end

function Discord:connect(token: string): ()
	if typeof(token) ~= "string" then
		print("[DiscordClientLuau] - Type of token must be a string.\n")
		return
	end

	native.connect(token, self.intents)
	print("[DiscordClientLuau] - Successfully sent token to the backend.")
end

function Discord:on(eventName: string, callback: any): ()
	if typeof(eventName) ~= "string" then
		print("[DiscordClientLuau] - Type of eventName must be a string.\n")
		return
	end

	native.on(eventName, callback)
end

function Discord:disconnect(): ()
	native.disconnect()
end

return Discord
