modded class ActionToggleTentOpen
{
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		TentBase tent = TentBase.Cast(target.GetObject());
		if (!tent)
			tent = TentBase.Cast(target.GetParent());
		return (!tent || !tent.DreamStorageLocked()) && super.ActionCondition(player, target, item);
	}
	override void OnExecuteServer(ActionData action_data)
	{
		TentBase tent = TentBase.Cast(action_data.m_Target.GetObject());
		if (!tent)
			tent = TentBase.Cast(action_data.m_Target.GetParent());
		if (!tent || !tent.DreamStorageLocked())
			super.OnExecuteServer(action_data);
	}
};
