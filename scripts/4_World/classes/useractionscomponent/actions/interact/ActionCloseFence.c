// Closing a gate with the vanilla action locks its code lock, so it is journalled too.
modded class ActionCloseFence
{
	override void OnStartServer(ActionData action_data)
	{
		Fence gate = Fence.Cast(action_data.m_Target.GetObject());
		DigitalCodeLock lock = DreamCodeLockRules.Find(gate);
		bool wasOpen = lock && lock.DreamManaged() && !lock.IsLocked();
		super.OnStartServer(action_data);
		if (wasOpen && lock.IsLocked())
			DreamCodeLockLog.AddForLock(action_data.m_Player, DreamCodeLockLog.CLOSE, gate);
	}
};
