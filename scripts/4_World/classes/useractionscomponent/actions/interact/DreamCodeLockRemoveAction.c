class DreamCodeLockRemoveAction : DreamCodeLockResetAction
{
	void DreamCodeLockRemoveAction() { m_Text = "#DREAM_DIGITALCODELOCK_REMOVE"; }
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(target);
		return lock && lock.DreamManaged() && !lock.IsLocked();
	}
	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(action_data.m_Target);
		if (lock)
			lock.DreamRemove(action_data.m_Player);
	}
};
