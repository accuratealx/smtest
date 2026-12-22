class DreamCodeLockAttachAction : ActionSingleUseBase
{
	void DreamCodeLockAttachAction()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_ATTACHITEM;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "#DREAM_DIGITALCODELOCK_ATTACH";
	}
	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINonRuined();
		m_ConditionTarget = new CCTCursor(3.0);
	}
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		EntityAI host = DreamCodeLockRules.TargetHost(target);
		TentBase tent = TentBase.Cast(host);
		// Only on a closed tent: it gets locked as soon as the code is set.
		return DigitalCodeLock.Cast(item) && !DigitalCodeLock_Bunker.Cast(item) && DreamCodeLockRules.CanAttach(host) && tent && tent.DreamEntrancesClosed();
	}
	override void OnExecuteClient(ActionData action_data)
	{
		EntityAI host = DreamCodeLockRules.TargetHost(action_data.m_Target);
		if (!host || !ActionCondition(action_data.m_Player, action_data.m_Target, action_data.m_MainItem))
			return;
		ClearInventoryReservationEx(action_data);
		DreamCodeLockKeypad.ExpectAttach(action_data.m_MainItem);
		action_data.m_Player.PredictiveTakeEntityToTargetAttachmentEx(host, action_data.m_MainItem, InventorySlots.GetSlotIdFromString(DreamCodeLockRules.SLOT));
	}

	override void OnExecuteServer(ActionData action_data)
	{
		// The client predicts the move, just like DayZ's construction attachment action.
		if (GetGame().IsMultiplayer())
		{
			ClearActionJuncture(action_data);
			return;
		}
		ClearInventoryReservationEx(action_data);
		EntityAI host = DreamCodeLockRules.TargetHost(action_data.m_Target);
		PlayerBase player = action_data.m_Player;
		if (!host || !player || !DreamCodeLockRules.InReach(player, host) || !ActionCondition(player, action_data.m_Target, action_data.m_MainItem))
			return;
		DreamCodeLockKeypad.ExpectAttach(action_data.m_MainItem);
		player.PredictiveTakeEntityToTargetAttachmentEx(host, action_data.m_MainItem, InventorySlots.GetSlotIdFromString(DreamCodeLockRules.SLOT));
	}
};
