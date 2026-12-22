//! Opens a locked gate or tent: the owner and members at once, anyone else after entering the code.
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
			DreamCodeLockHost.Open(lock);
		else
			DreamCodeLockKeypad.Show(lock, player);
	}
};
