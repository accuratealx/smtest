//! Owner only (or anyone while no code is set): drops the lock on the ground.
class DreamCodeLockRemoveAction : DreamCodeLockActionBase
{
	void DreamCodeLockRemoveAction()
	{
		m_Text = "#DREAM_DIGITALCODELOCK_REMOVE";
	}

	override protected bool LockCondition(PlayerBase player, DigitalCodeLock lock)
	{
		return !lock.HasPIN() || lock.DreamIsOwner(player);
	}

	override protected void Execute(PlayerBase player, DigitalCodeLock lock)
	{
		lock.DreamRemove(player);
	}
};
