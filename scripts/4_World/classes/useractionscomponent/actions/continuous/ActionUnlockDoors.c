modded class ActionUnlockDoors
{
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		return !DreamDoorTarget.IsRegistered(target) && super.ActionCondition(player, target, item);
	}
};
