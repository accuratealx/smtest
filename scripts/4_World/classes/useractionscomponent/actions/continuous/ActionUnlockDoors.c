modded class ActionUnlockDoors
{
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		DreamDoorTarget door = DreamDoorTarget.From(target);
		return (!door || !door.Registered()) && super.ActionCondition(player, target, item);
	}
};
