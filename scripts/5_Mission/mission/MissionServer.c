modded class MissionServer
{
	override void OnInit()
	{
		super.OnInit();
		DreamCodeLockRules.CreateDirectories();
		DreamCodeLockLog.Start();
		DreamCodeLockRules.LoadSettings();
	}

	override void OnMissionStart()
	{
		super.OnMissionStart();
		DreamDoorLocks.Load();
	}

	override void InvokeOnConnect(PlayerBase player, PlayerIdentity identity)
	{
		super.InvokeOnConnect(player, identity);
		if (!player || !identity)
			return;
		player.RPCSingleParam(DreamCodeLockRules.RPC_ADMIN, new Param1<bool>(DreamCodeLockRules.IsAdmin(player)), true, identity);
		DreamDoorLocks.SendAll(player);
	}
};
