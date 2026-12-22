class DreamCodeLockCloseAction : DreamCodeLockActionBase
{
	void DreamCodeLockCloseAction()
	{
		m_Text = "#DREAM_DIGITALCODELOCK_CLOSE";
	}

	override protected bool LockCondition(PlayerBase player, DigitalCodeLock lock)
	{
		Fence gate = Fence.Cast(lock.GetHierarchyParent());
		return lock.HasEnergy() && lock.HasPIN() && !lock.IsLocked() && (!gate || !gate.IsOpened());
	}

	override protected void Execute(PlayerBase player, DigitalCodeLock lock)
	{
		DreamCodeLockHost.Close(lock);
		DreamCodeLockLog.AddForLock(player, DreamCodeLockLog.CLOSE, lock.GetHierarchyParent());
	}

	override protected bool DoorCondition(PlayerBase player, DreamDoorTarget door)
	{
		return door.HasCode() && !door.IsLocked() && !door.IsOpen();
	}

	override protected void ExecuteDoor(PlayerBase player, DreamDoorTarget door)
	{
		DreamDoorHost.Close(door, DreamDoorLocks.Get(door.Id));
		DreamCodeLockLog.AddForDoor(player, DreamCodeLockLog.CLOSE, door.Host);
	}
};
