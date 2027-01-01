local secrets = require("./secrets")
local DiscordClient = require("./modules/DiscordClient/DiscordClient")
local intents = require("./modules/DiscordClient/IntentsValues")
local _Snowflake = require("./classes/Snowflake/SnowflakeClass")
local _Types = require("./modules/DiscordClient/Types")
local _Message = require("./classes/Message/MessageClass")

local intent = intents.Guilds + intents.MessageContent + intents.GuildMessages

--DiscordClient:on("READY", function(data)
--	print("[Luau] - HelloWorld!")
--end)

DiscordClient:setIntents(intent)
DiscordClient:connect(secrets.token)

DiscordClient:on("messageCreate", function(message)
	print("cllbck1")

	if message:isBot() then
		print("IsBot!")
		return
	end

	print("cllbck2")

	message:reply("hll")
	message:getCreatedAt()
end)
