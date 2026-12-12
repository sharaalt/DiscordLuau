local secrets = require("./secrets")
local DiscordClient = require("./modules/DiscordClient/DiscordClient")
local intents = require("./modules/DiscordClient/IntentsValues")
local Types = require("./modules/DiscordClient/Types")

local intent = intents.Guilds + intents.MessageContent + intents.GuildMessages

DiscordClient:on("READY", function(data)
	print("[Luau] - HelloWorld!")
end)

DiscordClient:setIntents(intent)
DiscordClient:connect(secrets.token)

DiscordClient:on("MESSAGE_CREATE", function(message)
	print(message.isBot)
	print(message.id)
	print(message:createdAt())
	if message.isBot then
		print("It's a bot!\n")
		return
	end

	message:reply("i hate shara\n-# Marc")
end)
