class DreamCodeLockActionBase : ActionInteractBase
{
	void DreamCodeLockActionBase()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_INTERACTONCE;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINone();
		m_ConditionTarget = new CCTCursor(3.0);
	}

	override bool IsLockTargetOnUse()
	{
		return false;
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		#ifndef NO_GUI
		if (GetGame().GetUIManager().GetMenu())
			return false;
		#endif
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(target);
		if (lock)
			return lock.DreamManaged() && LockCondition(player, lock);
		DreamDoorTarget door = DreamDoorTarget.From(target);
		return door && door.Registered() && DoorCondition(player, door);
	}

	protected bool LockCondition(PlayerBase player, DigitalCodeLock lock)
	{
		return false;
	}

	protected bool DoorCondition(PlayerBase player, DreamDoorTarget door)
	{
		return false;
	}

	override void OnExecuteServer(ActionData action_data)
	{
		PlayerBase player = action_data.m_Player;
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(action_data.m_Target);
		if (lock)
		{
			if (DreamCodeLockRules.CanUse(player, lock) && LockCondition(player, lock))
				Execute(player, lock);
			return;
		}
		DreamDoorTarget door = DreamDoorTarget.From(action_data.m_Target);
		if (door && door.Registered() && door.InReach(player) && player.GetIdentity() && DoorCondition(player, door))
			ExecuteDoor(player, door);
	}

	protected void Execute(PlayerBase player, DigitalCodeLock lock) {}

	protected void ExecuteDoor(PlayerBase player, DreamDoorTarget door) {}
};
