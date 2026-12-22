class DreamCodeLockSetCodeAction : DreamCodeLockActionBase
{
	void DreamCodeLockSetCodeAction()
	{
		m_Text = "#DREAM_DIGITALCODELOCK_SET_CODE";
	}

	override protected bool LockCondition(PlayerBase player, DigitalCodeLock lock)
	{
		return lock.HasEnergy() && !lock.HasPIN();
	}

	override protected void Execute(PlayerBase player, DigitalCodeLock lock)
	{
		if (lock.DreamMaySetCode(player))
			DreamCodeLockKeypad.Show(lock, player);
	}

	override protected bool DoorCondition(PlayerBase player, DreamDoorTarget door)
	{
		return !door.HasCode() && door.IsOwner(player);
	}

	override protected void ExecuteDoor(PlayerBase player, DreamDoorTarget door)
	{
		DreamDoorKeypad.Start(player, door, DreamDoorKeypad.SET_CODE);
	}
};
