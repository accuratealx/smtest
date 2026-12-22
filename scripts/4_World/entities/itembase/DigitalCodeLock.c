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

	bool DreamIsOwner(PlayerBase player)
	{
		if (!player || !player.GetIdentity())
			return false;
		if (GetGame().IsServer())
			return m_DreamAccessReady && m_DreamAccess.Owner != "" && m_DreamAccess.Owner == player.GetIdentity().GetPlainId();
		return m_DreamOwnerHash != 0 && player.GetIdentity().GetPlainId().Hash() == m_DreamOwnerHash;
	}

	string DreamOwnerId()
	{
		return m_DreamAccess.Owner;
	}

	protected void DreamSyncOwner()
	{
		if (GetGame().IsServer())
			DreamCodeLockLimit.Track(this, m_DreamAccess.Owner != "");
		m_DreamOwnerHash = 0;
		if (m_DreamAccess.Owner != "")
			m_DreamOwnerHash = m_DreamAccess.Owner.Hash();
		SetSynchDirty();
	}

	bool DreamAllowed(PlayerBase player)
	{
		if (!player || !player.GetIdentity() || !m_DreamAccessReady)
			return false;
		return DreamIsOwner(player) || m_DreamAccess.Guests.Contains(player.GetIdentity().GetPlainId());
	}

	bool DreamMaySetCode(PlayerBase player)
	{
		return m_DreamAccessReady && (m_DreamAccess.Owner == "" || DreamIsOwner(player));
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
		else if (!m_DreamAccess.Guests.Contains(uid) && !DreamIsOwner(player))
			m_DreamAccess.Guests.Set(uid, 1);
		DreamSyncOwner();
		DreamSaveAccess();
	}

	void DreamUpdateInventory()
	{
		EntityAI host = GetHierarchyParent();
		if (!IsLocked() || !DreamCodeLockRules.IsLockableTent(host))
		{
			DreamReleaseInventory();
			return;
		}
		if (m_DreamInventoryHost && host.GetInventory().IsInventoryLockedForLockType(HIDE_INV_FROM_SCRIPT))
			return;
		host.GetInventory().LockInventory(HIDE_INV_FROM_SCRIPT);
		m_DreamInventoryHost = host;
	}

	void DreamReleaseInventory()
	{
		if (!m_DreamInventoryHost)
			return;
		GameInventory inventory = m_DreamInventoryHost.GetInventory();
		if (inventory && inventory.IsInventoryLockedForLockType(HIDE_INV_FROM_SCRIPT))
			inventory.UnlockInventory(HIDE_INV_FROM_SCRIPT);
		m_DreamInventoryHost = null;
	}

	void DreamClearGuests()
	{
		m_DreamAccess.Guests.Clear();
		DreamSaveAccess();
	}

	void DreamRemove(PlayerBase player)
	{
		if (DreamCodeLockRules.CanUse(player, this) && (DreamMaySetCode(player) || DreamCodeLockRules.IsAdmin(player)))
			DreamDropAt(player);
	}

	void DreamDropAt(PlayerBase player)
	{
		EntityAI host = GetHierarchyParent();
		InventoryLocation source = new InventoryLocation();
		if (!host || !GetInventory().GetCurrentInventoryLocation(source))
			return;
		vector transform[4];
		player.GetTransform(transform);
		InventoryLocation target = new InventoryLocation();
		target.SetGround(this, transform);
		m_DreamRemoving = true;
		SetLockState(false);
		host.ServerTakeToDst(source, target);
		m_DreamRemoving = false;
		StartItemSoundServer(SoundConstants.ITEM_DIGITAL_LOCK_UNLOCK, 0);
	}

	override void StartItemSoundServer(int id, int slotId)
	{
		if (m_DreamRemoving || ((id == SoundConstants.ITEM_DIGITAL_LOCK_LOCK || id == SoundConstants.ITEM_DIGITAL_LOCK_UNLOCK) && !DigitalCodeLock_Bunker.Cast(this) && DreamCodeLockRules.IsLockableTent(GetHierarchyParent())))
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
		DreamCodeLockLimit.Track(this, false);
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
			GetGame().GetCallQueue(CALL_CATEGORY_GUI).CallLater(DreamCodeLockKeypad.OpenNewLock, 500, false, this);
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
