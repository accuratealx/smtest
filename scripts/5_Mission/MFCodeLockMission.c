// Made by PapaGordon
modded class MissionServer
{
	override void OnInit()
	{
		super.OnInit();
		MFCodeLockRules.Load();
	}

	override void InvokeOnConnect(PlayerBase player, PlayerIdentity identity)
	{
		super.InvokeOnConnect(player, identity);
		MFCodeLockRules.SendConfig(player, identity);
	}
};
