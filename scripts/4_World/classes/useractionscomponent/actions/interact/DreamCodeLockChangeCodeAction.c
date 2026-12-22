//! Owner only: the next code entered on the keypad replaces the old one and forgets all members.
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
};
