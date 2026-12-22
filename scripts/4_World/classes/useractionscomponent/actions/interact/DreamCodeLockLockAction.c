class DreamCodeLockLockAction : DreamCodeLockUseAction
{
	void DreamCodeLockLockAction() { m_Text = "#DREAM_DIGITALCODELOCK_LOCK"; }
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(target);
		if (!lock || !lock.DreamManaged() || !lock.HasEnergy() || !lock.HasPIN() || lock.IsLocked())
			return false;
		Fence gate = Fence.Cast(lock.GetHierarchyParent());
		return !gate || !gate.IsOpened();
	}
	override void OnExecuteClient(ActionData action_data) {}
	override void OnExecute(ActionData action_data) {}
	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(action_data.m_Target);
		if (!DreamCodeLockRules.CanUse(action_data.m_Player, lock) || !ActionCondition(action_data.m_Player, action_data.m_Target, null))
			return;
		lock.SetLockState(true);
	}
};
