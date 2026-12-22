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
		m_ConditionTarget = new CCTCursor(DreamCodeLockRules.REACH);
	}

	override bool IsLockTargetOnUse()
	{
		return false;
	}

	override void WriteToContext(ParamsWriteContext ctx, ActionData action_data)
	{
		super.WriteToContext(ctx, action_data);
		DreamCodeLockAim.Write(ctx, action_data.m_Target);
	}

	override bool ReadFromContext(ParamsReadContext ctx, out ActionReciveData action_recive_data)
	{
		return super.ReadFromContext(ctx, action_recive_data) && DreamCodeLockAim.Read(ctx, action_recive_data.m_Target);
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		#ifndef NO_GUI
		if (GetGame().GetUIManager().GetMenu())
			return false;
		#endif
		if (!DreamCodeLockAim.OnLockPart(target))
			return false;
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
