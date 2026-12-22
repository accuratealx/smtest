modded class BuildingBase
{
	override void OnDoorCloseFinish(DoorFinishParams params)
	{
		super.OnDoorCloseFinish(params);
		if (!GetGame().IsServer() || IsDoorLocked(params.param1))
			return;
		DreamDoorLock record = DreamDoorLocks.Get(DreamDoorLocks.KeyOf(this, params.param1));
		if (record && record.Locked && record.Code != "")
			LockDoor(params.param1);
	}
};
