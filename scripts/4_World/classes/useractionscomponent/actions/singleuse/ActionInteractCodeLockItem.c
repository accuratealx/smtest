modded class ActionInteractCodeLockItem
{
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (DreamCodeLockRules.TargetsManagedLock(target))
			return false;
		return super.ActionCondition(player, target, item);
	}
	override void OnExecuteServer(ActionData action_data)
	{
		if (!DreamCodeLockRules.TargetsManagedLock(action_data.m_Target))
			super.OnExecuteServer(action_data);
	}
};
