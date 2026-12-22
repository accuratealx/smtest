modded class ActionInteractCodeLockItem
{
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(target);
		if (lock && lock.DreamManaged())
			return false;
		return super.ActionCondition(player, target, item);
	}
	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(action_data.m_Target);
		if (!lock || !lock.DreamManaged())
			super.OnExecuteServer(action_data);
	}
};
