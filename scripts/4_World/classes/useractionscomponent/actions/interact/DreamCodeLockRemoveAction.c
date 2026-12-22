class DreamCodeLockRemoveAction : DreamCodeLockActionBase
{
	void DreamCodeLockRemoveAction()
	{
		m_Text = "#DREAM_DIGITALCODELOCK_REMOVE";
	}

	override protected bool LockCondition(PlayerBase player, DigitalCodeLock lock)
	{
		return !lock.HasPIN() || lock.DreamIsOwner(player) || DreamCodeLockRules.IsAdmin(player);
	}

	override protected void Execute(PlayerBase player, DigitalCodeLock lock)
	{
		EntityAI host = lock.GetHierarchyParent();
		lock.DreamRemove(player);
		if (lock.GetHierarchyParent() != host)
			DreamCodeLockLog.AddForLock(player, DreamCodeLockLog.REMOVE, host);
	}

	override protected bool DoorCondition(PlayerBase player, DreamDoorTarget door)
	{
		return door.IsOwner(player) || DreamCodeLockRules.IsAdmin(player);
	}

	override protected void ExecuteDoor(PlayerBase player, DreamDoorTarget door)
	{
		DreamDoorHost.Remove(player, door);
	}
};
