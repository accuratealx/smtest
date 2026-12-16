// Made by PapaGordon
modded class MissionServer
{
	override void OnInit()
	{
		super.OnInit();
		DreamCodeLockRules.Load();
	}

	override void InvokeOnConnect(PlayerBase player, PlayerIdentity identity)
	{
		super.InvokeOnConnect(player, identity);
		DreamCodeLockRules.SendConfig(player, identity);
	}
};
