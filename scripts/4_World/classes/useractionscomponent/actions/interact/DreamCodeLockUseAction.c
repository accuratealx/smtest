class DreamCodeLockUseAction : ActionInteractBase
{
	override bool IsUsingProxies() { return true; }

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

	protected void OpenKeypad(ActionData data)
	{
		#ifndef NO_GUI
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(data.m_Target);
		if (!lock)
			return;
		DigitalCodeLockUIBase menu = DigitalCodeLockUIBase.Cast(GetGame().GetUIManager().EnterScriptedMenu(MENU_DIGITAL_CODELOCK, null));
		if (menu)
			menu.SetTargetLock(lock.GetCodeLockComponent());
		#endif
	}

	override void OnExecuteClient(ActionData action_data)
	{
		OpenKeypad(action_data);
	}

	override void OnExecute(ActionData action_data)
	{
		if (!GetGame().IsMultiplayer())
			OpenKeypad(action_data);
	}

	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(action_data.m_Target);
		if (!DreamCodeLockRules.CanUse(action_data.m_Player, lock) || !lock.HasEnergy())
			return;
		if (lock.HasPIN() && lock.DreamAllowed(action_data.m_Player))
		{
			lock.SetLockState(false);
			GetGame().RPCSingleParam(lock, ERPCs.RPC_CODE_LOCK_RESPONSE, new Param1<bool>(true), true, action_data.m_Player.GetIdentity());
		}
	}
};
