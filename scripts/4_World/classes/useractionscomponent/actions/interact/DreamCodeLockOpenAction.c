class DreamCodeLockOpenAction : DreamCodeLockActionBase
{
	void DreamCodeLockOpenAction()
	{
		m_Text = "#DREAM_DIGITALCODELOCK_OPEN";
	}

	override protected bool LockCondition(PlayerBase player, DigitalCodeLock lock)
	{
		return lock.HasEnergy() && lock.HasPIN() && lock.IsLocked();
	}

	override protected void Execute(PlayerBase player, DigitalCodeLock lock)
	{
		if (lock.DreamAllowed(player))
		{
			DreamCodeLockHost.Open(lock);
			DreamCodeLockLog.AddForLock(player, DreamCodeLockLog.OPEN, lock.GetHierarchyParent());
		}
		else
			DreamCodeLockKeypad.Show(lock, player);
	}

	override protected bool DoorCondition(PlayerBase player, DreamDoorTarget door)
	{
		return door.HasCode() && door.IsLocked();
	}

	override protected void ExecuteDoor(PlayerBase player, DreamDoorTarget door)
	{
		DreamDoorLock record = DreamDoorLocks.Get(door.Id);
		if (record.Allowed(player))
		{
			DreamDoorHost.Open(door, record);
			DreamCodeLockLog.AddForDoor(player, DreamCodeLockLog.OPEN, door.Host);
		}
		else
			DreamDoorKeypad.Start(player, door, DreamDoorKeypad.OPEN);
	}
};
