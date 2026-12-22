//! Opens the keypad for a lock that has no code yet, e.g. when the keypad was closed after attaching.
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
};
