class DreamCodeLockUseAction : ActionInteractBase
{
	void DreamCodeLockUseAction()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_ATTACHITEM;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "#DREAM_DIGITALCODELOCK_USE";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINone();
		m_ConditionTarget = new CCTCursor(3.0);
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(target);
		return lock && lock.DreamManaged() && lock.HasEnergy() && (!lock.HasPIN() || lock.IsLocked());
	}

	// The server decides: owners and guests open at once, others get the keypad.
	// Opening it on the client right away made it flash before the gate opened.
	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(action_data.m_Target);
		if (!DreamCodeLockRules.CanUse(action_data.m_Player, lock) || !lock.HasEnergy())
			return;
		if (lock.HasPIN() && lock.DreamAllowed(action_data.m_Player))
		{
			lock.SetLockState(false);
			return;
		}
		if (GetGame().IsMultiplayer())
			GetGame().RPCSingleParam(lock, DreamCodeLockRules.RPC_OPEN_KEYPAD, new Param1<bool>(true), true, action_data.m_Player.GetIdentity());
		else
			DreamCodeLockRules.OpenKeypad(lock);
	}
};
