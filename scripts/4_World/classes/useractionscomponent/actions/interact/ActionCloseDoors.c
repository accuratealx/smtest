modded class ActionCloseDoors
{
	override void OnStartServer(ActionData action_data)
	{
		super.OnStartServer(action_data);
		DreamDoorTarget door = DreamDoorTarget.From(action_data.m_Target);
		if (!door)
			return;
		DreamDoorLock record = DreamDoorLocks.Get(door.Id);
		if (record && record.Code != "")
		{
			DreamDoorHost.Close(door, record);
			DreamCodeLockLog.AddForDoor(action_data.m_Player, DreamCodeLockLog.CLOSE, door.Host);
		}
	}
};
