export type callback = (interaction: any) -> ()

--[[
	Exposes the C++ networking side to the luau side.
]]
declare __DiscordNative: {
	--[[
		Passes intents to the backend.
		@param newIntent number The intent number you want to send.
		@return ()
	]]
	setIntents: (newIntent: number) -> (),
	connect: (token: string) -> (),
	on: (eventName: string, callback: callback) -> (),
	disconnect: () -> ()
}