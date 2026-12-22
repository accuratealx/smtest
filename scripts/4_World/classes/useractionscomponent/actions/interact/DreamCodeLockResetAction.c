class DreamCodeLockResetAction : DreamCodeLockUseAction
{
	void DreamCodeLockResetAction() { m_Text = "#DREAM_DIGITALCODELOCK_RESET"; }
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(target);
		return lock && lock.DreamManaged() && lock.HasPIN() && !lock.IsLocked();
	}
	override void OnExecuteClient(ActionData action_data) {}
	override void OnExecute(ActionData action_data) {}
	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(action_data.m_Target);
		if (lock)
			lock.DreamResetOwnerCode(action_data.m_Player);
	}
};
