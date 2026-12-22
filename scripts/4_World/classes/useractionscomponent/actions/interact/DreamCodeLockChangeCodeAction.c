class DreamCodeLockChangeCodeAction : DreamCodeLockActionBase
{
	void DreamCodeLockChangeCodeAction()
	{
		m_Text = "#DREAM_DIGITALCODELOCK_CHANGE_CODE";
	}

	override protected bool LockCondition(PlayerBase player, DigitalCodeLock lock)
	{
		return lock.HasEnergy() && lock.HasPIN() && lock.DreamIsOwner(player);
	}

	override protected void Execute(PlayerBase player, DigitalCodeLock lock)
	{
		DreamCodeLockKeypad.StartCodeChange(lock, player);
	}

	override protected bool DoorCondition(PlayerBase player, DreamDoorTarget door)
	{
		return door.HasCode() && door.IsOwner(player);
	}

	override protected void ExecuteDoor(PlayerBase player, DreamDoorTarget door)
	{
		DreamDoorKeypad.Start(player, door, DreamDoorKeypad.CHANGE_CODE);
	}
};
