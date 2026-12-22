//! Closes and locks a gate or tent. An open gate is left to the vanilla close action, which locks it too.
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
	}
};
