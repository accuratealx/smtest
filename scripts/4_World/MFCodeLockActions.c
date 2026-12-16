// Made by PapaGordon
class MFCodeLockUseAction : ActionInteractBase
{
	override bool IsUsingProxies() { return true; }

	void MFCodeLockUseAction()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_ATTACHITEM;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "#STR_MFCL_USE";
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINone();
		m_ConditionTarget = new CCTCursor(3.0);
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		DigitalCodeLock lock = MFCodeLockRules.TargetLock(target);
		return lock && lock.MFManaged() && lock.HasEnergy() && (!lock.HasPIN() || lock.IsLocked());
	}

	protected void OpenKeypad(ActionData data)
	{
		#ifndef NO_GUI
		DigitalCodeLock lock = MFCodeLockRules.TargetLock(data.m_Target);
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
		DigitalCodeLock lock = MFCodeLockRules.TargetLock(action_data.m_Target);
		if (!MFCodeLockRules.CanUse(action_data.m_Player, lock) || !lock.HasEnergy())
			return;
		if (lock.HasPIN() && lock.MFAllowed(action_data.m_Player))
		{
			lock.SetLockState(false);
			GetGame().RPCSingleParam(lock, ERPCs.RPC_CODE_LOCK_RESPONSE, new Param1<bool>(true), true, action_data.m_Player.GetIdentity());
			MFCodeLockRules.Log("remembered access", action_data.m_Player, lock);
		}
	}
};

class MFCodeLockLockAction : MFCodeLockUseAction
{
	void MFCodeLockLockAction() { m_Text = "#STR_MFCL_LOCK"; }
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		DigitalCodeLock lock = MFCodeLockRules.TargetLock(target);
		if (!lock || !lock.MFManaged() || !lock.HasEnergy() || !lock.HasPIN() || lock.IsLocked())
			return false;
		Fence gate = Fence.Cast(lock.GetHierarchyParent());
		return !gate || !gate.IsOpened();
	}
	override void OnExecuteClient(ActionData action_data) {}
	override void OnExecute(ActionData action_data) {}
	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = MFCodeLockRules.TargetLock(action_data.m_Target);
		if (!MFCodeLockRules.CanUse(action_data.m_Player, lock) || !ActionCondition(action_data.m_Player, action_data.m_Target, null))
			return;
		lock.SetLockState(true);
	}
};

class MFCodeLockResetAction : MFCodeLockUseAction
{
	void MFCodeLockResetAction() { m_Text = "#STR_MFCL_RESET"; }
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		DigitalCodeLock lock = MFCodeLockRules.TargetLock(target);
		return lock && lock.MFManaged() && lock.HasPIN() && !lock.IsLocked();
	}
	override void OnExecuteClient(ActionData action_data) {}
	override void OnExecute(ActionData action_data) {}
	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = MFCodeLockRules.TargetLock(action_data.m_Target);
		if (lock)
			lock.MFResetOwnerCode(action_data.m_Player);
	}
};

class MFCodeLockClearGuestsAction : MFCodeLockResetAction
{
	void MFCodeLockClearGuestsAction() { m_Text = "#STR_MFCL_CLEAR"; }
	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = MFCodeLockRules.TargetLock(action_data.m_Target);
		if (lock)
			lock.MFClearGuests(action_data.m_Player);
	}
};

class MFCodeLockRemoveAction : MFCodeLockResetAction
{
	void MFCodeLockRemoveAction() { m_Text = "#STR_MFCL_REMOVE"; }
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		DigitalCodeLock lock = MFCodeLockRules.TargetLock(target);
		return lock && lock.MFManaged() && !lock.IsLocked();
	}
	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = MFCodeLockRules.TargetLock(action_data.m_Target);
		if (lock)
			lock.MFRemove(action_data.m_Player);
	}
};

class MFCodeLockAttachAction : ActionSingleUseBase
{
	override bool IsUsingProxies() { return true; }

	void MFCodeLockAttachAction()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_ATTACHITEM;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "#STR_MFCL_ATTACH";
	}
	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINonRuined();
		m_ConditionTarget = new CCTCursor(3.0);
	}
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		return DigitalCodeLock.Cast(item) && !DigitalCodeLock_Bunker.Cast(item) && MFCodeLockRules.CanAttach(MFCodeLockRules.TargetHost(target));
	}
	override void OnExecuteClient(ActionData action_data)
	{
		EntityAI host = MFCodeLockRules.TargetHost(action_data.m_Target);
		if (!host || !ActionCondition(action_data.m_Player, action_data.m_Target, action_data.m_MainItem))
			return;
		ClearInventoryReservationEx(action_data);
		action_data.m_Player.PredictiveTakeEntityToTargetAttachmentEx(host, action_data.m_MainItem, InventorySlots.GetSlotIdFromString(MFCodeLockRules.SLOT));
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
		EntityAI host = MFCodeLockRules.TargetHost(action_data.m_Target);
		PlayerBase player = action_data.m_Player;
		if (!host || !player || !MFCodeLockRules.InReach(player, host) || !ActionCondition(player, action_data.m_Target, action_data.m_MainItem))
			return;
		player.PredictiveTakeEntityToTargetAttachmentEx(host, action_data.m_MainItem, InventorySlots.GetSlotIdFromString(MFCodeLockRules.SLOT));
	}
};

modded class ActionConstructor
{
	override void RegisterActions(TTypenameArray actions)
	{
		super.RegisterActions(actions);
		actions.Insert(MFCodeLockUseAction);
		actions.Insert(MFCodeLockLockAction);
		actions.Insert(MFCodeLockResetAction);
		actions.Insert(MFCodeLockClearGuestsAction);
		actions.Insert(MFCodeLockRemoveAction);
		actions.Insert(MFCodeLockAttachAction);
	}
};

modded class PlayerBase
{
	override void SetActions(out TInputActionMap InputActionMap)
	{
		super.SetActions(InputActionMap);
		AddAction(MFCodeLockUseAction, InputActionMap);
		AddAction(MFCodeLockLockAction, InputActionMap);
		AddAction(MFCodeLockResetAction, InputActionMap);
		AddAction(MFCodeLockClearGuestsAction, InputActionMap);
		AddAction(MFCodeLockRemoveAction, InputActionMap);
	}
	override void OnRPC(PlayerIdentity sender, int rpc_type, ParamsReadContext ctx)
	{
		super.OnRPC(sender, rpc_type, ctx);
		if (rpc_type == MFCodeLockRules.CONFIG_RPC && !GetGame().IsServer())
		{
			array<string> types;
			if (ctx.Read(types) && types)
				MFCodeLockRules.Config.StorageTypes = types;
		}
	}
};

modded class ActionInteractCodeLockItem
{
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		DigitalCodeLock lock = MFCodeLockRules.TargetLock(target);
		if (lock && lock.MFManaged())
			return false;
		return super.ActionCondition(player, target, item);
	}
	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = MFCodeLockRules.TargetLock(action_data.m_Target);
		if (!lock || !lock.MFManaged())
			super.OnExecuteServer(action_data);
	}
};

modded class ActionResetCodeOnCodeLock
{
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		DigitalCodeLock lock = MFCodeLockRules.TargetLock(target);
		if (lock && lock.MFManaged())
			return false;
		return super.ActionCondition(player, target, item);
	}
	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = MFCodeLockRules.TargetLock(action_data.m_Target);
		if (!lock || !lock.MFManaged())
			super.OnExecuteServer(action_data);
	}
};
