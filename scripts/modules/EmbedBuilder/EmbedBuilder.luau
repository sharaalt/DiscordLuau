local EmbedBuilder = {}
EmbedBuilder.__index = EmbedBuilder

function EmbedBuilder.new()
	local self = setmetatable({}, EmbedBuilder)

	return self
end

return EmbedBuilder
