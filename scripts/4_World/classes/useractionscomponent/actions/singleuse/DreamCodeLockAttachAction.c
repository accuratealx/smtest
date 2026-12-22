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
		return DigitalCodeLock.Cast(item) && !DigitalCodeLock_Bunker.Cast(item) && DreamCodeLockAim.OnLockPart(target) && DreamCodeLockRules.CanAttach(DreamCodeLockRules.TargetHost(target));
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
