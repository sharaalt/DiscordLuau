local secrets = require("./secrets")
local DiscordClient = require("./modules/DiscordClient/DiscordClient")
local intents = require("./modules/DiscordClient/IntentsValues")

local intent = intents.Guilds + intents.MessageContent + intents.GuildMessages

DiscordClient:setIntents(intent)
DiscordClient:connect(secrets.token)
DiscordClient:on("MESSAGE_CREATE", function(data)
	print("MessageRecieved\n")
end)
