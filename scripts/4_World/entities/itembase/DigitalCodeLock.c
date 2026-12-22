modded class DigitalCodeLock
{
	protected ref DreamCodeLockAccess m_DreamAccess = new DreamCodeLockAccess();
	protected bool m_DreamRemoving;
	protected bool m_DreamAccessReady = true;
	protected EntityAI m_DreamInventoryHost;
	protected int m_DreamOwnerHash;

	override protected void Init()
	{
		super.Init();
		RegisterNetSyncVariableInt("m_DreamOwnerHash");
	}

	bool DreamManaged()
	{
		return !DigitalCodeLock_Bunker.Cast(this) && GetHierarchyParent() && (Fence.Cast(GetHierarchyParent()) || DreamCodeLockRules.IsLockableTent(GetHierarchyParent()));
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(DreamCodeLockAttachAction);
		AddAction(DreamDoorLockAttachAction);
	}

	bool DreamOwner(PlayerBase player)
	{
		return player && player.GetIdentity() && m_DreamAccessReady && m_DreamAccess.Owner != "" && m_DreamAccess.Owner == player.GetIdentity().GetPlainId();
	}

	bool DreamIsOwner(PlayerBase player)
	{
		if (GetGame().IsServer())
			return DreamOwner(player);
		return m_DreamOwnerHash != 0 && player && player.GetIdentity() && player.GetIdentity().GetPlainId().Hash() == m_DreamOwnerHash;
	}

	protected void DreamSyncOwner()
	{
		m_DreamOwnerHash = 0;
		if (m_DreamAccess.Owner != "")
			m_DreamOwnerHash = m_DreamAccess.Owner.Hash();
		SetSynchDirty();
	}

	bool DreamAllowed(PlayerBase player)
	{
		if (!player || !player.GetIdentity() || !m_DreamAccessReady)
			return false;
		return DreamOwner(player) || m_DreamAccess.Guests.Contains(player.GetIdentity().GetPlainId());
	}

	bool DreamMaySetCode(PlayerBase player)
	{
		return m_DreamAccessReady && (m_DreamAccess.Owner == "" || DreamOwner(player));
	}

	bool DreamSaveAccess()
	{
		if (!GetGame().IsServer() || !m_DreamAccessReady)
			return false;
		string path = DreamCodeLockAccess.PathFor(this);
		if (path == "")
			return true;
		m_DreamAccess.CodeTag = DreamCodeLockAccess.Tag(GetLockPIN());
		string error;
		if (m_DreamAccess.Save(path, error))
			return true;
		m_DreamAccessReady = false;
		ErrorEx("DreamDigitalCodeLock: access data could not be saved. " + error);
		return false;
	}

	void DreamLoadAccess()
	{
		string path = DreamCodeLockAccess.PathFor(this);
		if (path == "" || !FileExist(path))
			return;
		string error;
		DreamCodeLockAccess loaded = DreamCodeLockAccess.Load(path, error);
		if (!loaded)
		{
			m_DreamAccessReady = false;
			ErrorEx("DreamDigitalCodeLock: invalid access data, remembered access disabled. " + error);
			return;
		}
		if (loaded.CodeTag == DreamCodeLockAccess.Tag(GetLockPIN()))
			m_DreamAccess = loaded;
		DreamSyncOwner();
	}

	void DreamRemember(PlayerBase player)
	{
		if (!player || !player.GetIdentity() || !m_DreamAccessReady)
			return;
		string uid = player.GetIdentity().GetPlainId();
		if (m_DreamAccess.Owner == "")
			m_DreamAccess.Owner = uid;
		else if (!m_DreamAccess.Guests.Contains(uid) && !DreamOwner(player))
			m_DreamAccess.Guests.Set(uid, 1);
		DreamSyncOwner();
		DreamSaveAccess();
	}

	void DreamUpdateInventory()
	{
		EntityAI host = GetHierarchyParent();
		if (!host || !DreamCodeLockRules.IsLockableTent(host))
			return;
		if (IsLocked())
		{
			if (!m_DreamInventoryHost || !host.GetInventory().IsInventoryLockedForLockType(HIDE_INV_FROM_SCRIPT))
			{
				host.GetInventory().LockInventory(HIDE_INV_FROM_SCRIPT);
				m_DreamInventoryHost = host;
			}
		}
		else
			DreamReleaseInventory();
	}

	void DreamReleaseInventory()
	{
		if (m_DreamInventoryHost)
		{
			GameInventory inventory = m_DreamInventoryHost.GetInventory();
			if (inventory && inventory.IsInventoryLockedForLockType(HIDE_INV_FROM_SCRIPT))
				inventory.UnlockInventory(HIDE_INV_FROM_SCRIPT);
			m_DreamInventoryHost = null;
		}
	}

	void DreamClearGuests()
	{
		m_DreamAccess.Guests.Clear();
		DreamSaveAccess();
	}

	void DreamRemove(PlayerBase player)
	{
		if (!DreamCodeLockRules.CanUse(player, this) || (!DreamMaySetCode(player) && !DreamCodeLockRules.IsAdmin(player)))
			return;
		EntityAI host = GetHierarchyParent();
		InventoryLocation source = new InventoryLocation();
		if (!host || !GetInventory().GetCurrentInventoryLocation(source))
			return;
		vector transform[4];
		player.GetTransform(transform);
		InventoryLocation target = new InventoryLocation();
		target.SetGround(this, transform);
		SetLockState(false);
		m_DreamRemoving = true;
		host.ServerTakeToDst(source, target);
		m_DreamRemoving = false;
	}

	override void StartItemSoundServer(int id, int slotId)
	{
		if ((id == SoundConstants.ITEM_DIGITAL_LOCK_LOCK || id == SoundConstants.ITEM_DIGITAL_LOCK_UNLOCK) && !DigitalCodeLock_Bunker.Cast(this) && DreamCodeLockRules.IsLockableTent(GetHierarchyParent()))
			return;
		super.StartItemSoundServer(id, slotId);
	}

	override bool HasValidParent()
	{
		if (!DigitalCodeLock_Bunker.Cast(this) && DreamCodeLockRules.IsLockableTent(GetHierarchyParent()))
			return true;
		return super.HasValidParent();
	}

	override bool CanDetachAttachment(EntityAI parent)
	{
		if (DreamManaged() && (HasPIN() || m_DreamAccess.Owner != "" || !m_DreamAccessReady))
			return m_DreamRemoving && !IsLocked();
		return super.CanDetachAttachment(parent);
	}

	override bool CanReleaseAttachment(EntityAI attachment)
	{
		if (DreamManaged() && HasPIN())
			return false;
		return super.CanReleaseAttachment(attachment);
	}

	override void EEDelete(EntityAI parent)
	{
		DreamReleaseInventory();
		super.EEDelete(parent);
	}

	override void OnWasDetached(EntityAI parent, int slot_id)
	{
		DreamReleaseInventory();
		if (GetGame().IsServer() && !DigitalCodeLock_Bunker.Cast(this))
		{
			m_DreamAccess = new DreamCodeLockAccess();
			DreamSyncOwner();
			string path = DreamCodeLockAccess.PathFor(this);
			if (path != "" && FileExist(path))
				DeleteFile(path);
		}
		super.OnWasDetached(parent, slot_id);
	}

	override void OnWasAttached(EntityAI parent, int slot_id)
	{
		super.OnWasAttached(parent, slot_id);
		if (DreamCodeLockKeypad.TakeAttach(this))
			GetGame().GetCallQueue(CALL_CATEGORY_GUI).CallLater(DreamOpenNewKeypad, 500);
	}

	protected void DreamOpenNewKeypad()
	{
		if (DreamManaged() && !HasPIN() && HasEnergy())
			DreamCodeLockKeypad.Open(this);
	}

	override void OnStoreSave(ParamsWriteContext ctx)
	{
		super.OnStoreSave(ctx);
		if (DreamManaged())
			DreamSaveAccess();
	}

	override void AfterStoreLoad()
	{
		super.AfterStoreLoad();
		if (GetGame().IsServer() && !DigitalCodeLock_Bunker.Cast(this))
			DreamLoadAccess();
		DreamUpdateInventory();
	}

	override void OnVariablesSynchronized()
	{
		super.OnVariablesSynchronized();
		DreamUpdateInventory();
	}

	override void OnRPC(PlayerIdentity sender, int rpc_type, ParamsReadContext ctx)
	{
		if (!GetGame().IsServer() && rpc_type == DreamCodeLockRules.RPC_OPEN_KEYPAD)
		{
			DreamCodeLockKeypad.Open(this);
			return;
		}
		super.OnRPC(sender, rpc_type, ctx);
	}
};
