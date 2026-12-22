class DreamDoorLockAttachAction : ActionSingleUseBase
{
	void DreamDoorLockAttachAction()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_ATTACHITEM;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "#DREAM_DIGITALCODELOCK_ATTACH";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINonRuined();
		m_ConditionTarget = new CCTCursor(DreamCodeLockRules.REACH);
	}

	override bool IsLockTargetOnUse()
	{
		return false;
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		DigitalCodeLock lock = DigitalCodeLock.Cast(item);
		if (!lock || DigitalCodeLock_Bunker.Cast(lock))
			return false;
		Battery9V battery = lock.GetBattery();
		if (!battery || battery.GetCompEM().GetEnergy() <= 0)
			return false;
		DreamDoorTarget door = DreamDoorTarget.From(target);
		return door && DreamDoorHost.CanAttach(door);
	}

	override void OnExecuteServer(ActionData action_data)
	{
		PlayerBase player = action_data.m_Player;
		DigitalCodeLock lock = DigitalCodeLock.Cast(action_data.m_MainItem);
		DreamDoorTarget door = DreamDoorTarget.From(action_data.m_Target);
		if (player.GetIdentity() && door && door.InReach(player) && ActionCondition(player, action_data.m_Target, lock))
			DreamDoorHost.Attach(player, lock, door);
	}
};
