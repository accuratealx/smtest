// Made by PapaGordon
class DreamCodeLockUseAction : ActionInteractBase
{
	override bool IsUsingProxies() { return true; }

	void DreamCodeLockUseAction()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_ATTACHITEM;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "#STR_DREAMCL_USE";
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
			DreamCodeLockRules.Log("remembered access", action_data.m_Player, lock);
		}
	}
};

class DreamCodeLockLockAction : DreamCodeLockUseAction
{
	void DreamCodeLockLockAction() { m_Text = "#STR_DREAMCL_LOCK"; }
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(target);
		if (!lock || !lock.DreamManaged() || !lock.HasEnergy() || !lock.HasPIN() || lock.IsLocked())
			return false;
		Fence gate = Fence.Cast(lock.GetHierarchyParent());
		return !gate || !gate.IsOpened();
	}
	override void OnExecuteClient(ActionData action_data) {}
	override void OnExecute(ActionData action_data) {}
	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(action_data.m_Target);
		if (!DreamCodeLockRules.CanUse(action_data.m_Player, lock) || !ActionCondition(action_data.m_Player, action_data.m_Target, null))
			return;
		lock.SetLockState(true);
	}
};

class DreamCodeLockResetAction : DreamCodeLockUseAction
{
	void DreamCodeLockResetAction() { m_Text = "#STR_DREAMCL_RESET"; }
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(target);
		return lock && lock.DreamManaged() && lock.HasPIN() && !lock.IsLocked();
	}
	override void OnExecuteClient(ActionData action_data) {}
	override void OnExecute(ActionData action_data) {}
	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(action_data.m_Target);
		if (lock)
			lock.DreamResetOwnerCode(action_data.m_Player);
	}
};

class DreamCodeLockClearGuestsAction : DreamCodeLockResetAction
{
	void DreamCodeLockClearGuestsAction() { m_Text = "#STR_DREAMCL_CLEAR"; }
	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(action_data.m_Target);
		if (lock)
			lock.DreamClearGuests(action_data.m_Player);
	}
};

class DreamCodeLockRemoveAction : DreamCodeLockResetAction
{
	void DreamCodeLockRemoveAction() { m_Text = "#STR_DREAMCL_REMOVE"; }
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(target);
		return lock && lock.DreamManaged() && !lock.IsLocked();
	}
	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(action_data.m_Target);
		if (lock)
			lock.DreamRemove(action_data.m_Player);
	}
};

class DreamCodeLockAttachAction : ActionSingleUseBase
{
	override bool IsUsingProxies() { return true; }

	void DreamCodeLockAttachAction()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_ATTACHITEM;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_Text = "#STR_DREAMCL_ATTACH";
	}
	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINonRuined();
		m_ConditionTarget = new CCTCursor(3.0);
	}
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		return DigitalCodeLock.Cast(item) && !DigitalCodeLock_Bunker.Cast(item) && DreamCodeLockRules.CanAttach(DreamCodeLockRules.TargetHost(target));
	}
	override void OnExecuteClient(ActionData action_data)
	{
		EntityAI host = DreamCodeLockRules.TargetHost(action_data.m_Target);
		if (!host || !ActionCondition(action_data.m_Player, action_data.m_Target, action_data.m_MainItem))
			return;
		ClearInventoryReservationEx(action_data);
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
		player.PredictiveTakeEntityToTargetAttachmentEx(host, action_data.m_MainItem, InventorySlots.GetSlotIdFromString(DreamCodeLockRules.SLOT));
	}
};

modded class ActionConstructor
{
	override void RegisterActions(TTypenameArray actions)
	{
		super.RegisterActions(actions);
		actions.Insert(DreamCodeLockUseAction);
		actions.Insert(DreamCodeLockLockAction);
		actions.Insert(DreamCodeLockResetAction);
		actions.Insert(DreamCodeLockClearGuestsAction);
		actions.Insert(DreamCodeLockRemoveAction);
		actions.Insert(DreamCodeLockAttachAction);
	}
};

modded class PlayerBase
{
	override void SetActions(out TInputActionMap InputActionMap)
	{
		super.SetActions(InputActionMap);
		AddAction(DreamCodeLockUseAction, InputActionMap);
		AddAction(DreamCodeLockLockAction, InputActionMap);
		AddAction(DreamCodeLockResetAction, InputActionMap);
		AddAction(DreamCodeLockClearGuestsAction, InputActionMap);
		AddAction(DreamCodeLockRemoveAction, InputActionMap);
	}
	override void OnRPC(PlayerIdentity sender, int rpc_type, ParamsReadContext ctx)
	{
		super.OnRPC(sender, rpc_type, ctx);
		if (rpc_type == DreamCodeLockRules.CONFIG_RPC && !GetGame().IsServer())
		{
			array<string> types;
			if (ctx.Read(types) && types)
				DreamCodeLockRules.Config.StorageTypes = types;
		}
	}
};

modded class ActionInteractCodeLockItem
{
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(target);
		if (lock && lock.DreamManaged())
			return false;
		return super.ActionCondition(player, target, item);
	}
	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(action_data.m_Target);
		if (!lock || !lock.DreamManaged())
			super.OnExecuteServer(action_data);
	}
};

modded class ActionResetCodeOnCodeLock
{
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(target);
		if (lock && lock.DreamManaged())
			return false;
		return super.ActionCondition(player, target, item);
	}
	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(action_data.m_Target);
		if (!lock || !lock.DreamManaged())
			super.OnExecuteServer(action_data);
	}
};
