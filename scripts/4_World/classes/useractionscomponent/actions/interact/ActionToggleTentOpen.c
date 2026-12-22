modded class ActionToggleTentOpen
{
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		return !DreamBlocked(target) && super.ActionCondition(player, target, item);
	}

	override void OnExecuteServer(ActionData action_data)
	{
		if (!DreamBlocked(action_data.m_Target))
			super.OnExecuteServer(action_data);
	}

	// With a code lock on the tent, its Open and Close actions handle the entrances.
	protected bool DreamBlocked(ActionTarget target)
	{
		TentBase tent = TentBase.Cast(target.GetParent());
		if (!tent || !target.GetObject())
			return false;
		array<string> selections = new array<string>();
		target.GetObject().GetActionComponentNameList(target.GetComponentIndex(), selections);
		foreach (string selection : selections)
		{
			if (tent.CanToggleAnimations(selection) && tent.DreamToggleBlocked(selection))
				return true;
		}
		return false;
	}
};
