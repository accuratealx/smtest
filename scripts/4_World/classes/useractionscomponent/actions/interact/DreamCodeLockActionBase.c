//! Shared setup of the code lock actions; the server checks reach and sight again before Execute.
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

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		#ifndef NO_GUI
		if (GetGame().GetUIManager().GetMenu())
			return false;
		#endif
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(target);
		return lock && lock.DreamManaged() && LockCondition(player, lock);
	}

	//! When the action is offered for a lock of this mod.
	protected bool LockCondition(PlayerBase player, DigitalCodeLock lock)
	{
		return false;
	}

	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(action_data.m_Target);
		if (DreamCodeLockRules.CanUse(action_data.m_Player, lock) && LockCondition(action_data.m_Player, lock))
			Execute(action_data.m_Player, lock);
	}

	//! Does the action on the server.
	protected void Execute(PlayerBase player, DigitalCodeLock lock) {}
};
