// Made by PapaGordon
modded class DigitalCodeLock
{
	protected ref DreamCodeLockAccess m_DreamAccess = new DreamCodeLockAccess();
	protected ref map<string, int> m_DreamRequests = new map<string, int>();
	protected bool m_DreamRemoving;
	protected bool m_DreamAccessReady = true;
	protected EntityAI m_DreamInventoryHost;

	bool DreamManaged()
	{
		return !DigitalCodeLock_Bunker.Cast(this) && GetHierarchyParent() && (Fence.Cast(GetHierarchyParent()) || DreamCodeLockRules.IsStorage(GetHierarchyParent()));
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(DreamCodeLockAttachAction);
	}

	bool DreamOwner(PlayerBase player)
	{
		return player && player.GetIdentity() && m_DreamAccessReady && m_DreamAccess.Owner != "" && m_DreamAccess.Owner == player.GetIdentity().GetId();
	}

	bool DreamAllowed(PlayerBase player)
	{
		if (!player || !player.GetIdentity() || !m_DreamAccessReady)
			return false;
		return DreamOwner(player) || m_DreamAccess.Guests.Find(player.GetIdentity().GetId()) >= 0;
	}

	bool DreamMaySetCode(PlayerBase player)
	{
		return m_DreamAccessReady && (m_DreamAccess.Owner == "" || DreamOwner(player));
	}

	string DreamAccessPath()
	{
		int a, b, c, d;
		GetPersistentID(a, b, c, d);
		if (a == 0 && b == 0 && c == 0 && d == 0)
			return "";
		return DreamCodeLockRules.DIRECTORY + "/" + a.ToString() + "_" + b.ToString() + "_" + c.ToString() + "_" + d.ToString() + ".json";
	}

	bool DreamSaveAccess()
	{
		if (!GetGame().IsServer() || !m_DreamAccessReady)
			return false;
		string path = DreamAccessPath();
		if (path == "")
			return true; // Newly spawned items get their persistent ID on the first save.
		DreamCodeLockRules.Load();
		m_DreamAccess.CodeTag = GetLockPIN().Length() * 1000000 + GetLockPIN().ToInt();
		string temporary = path + ".tmp";
		string error;
		bool saved = JsonFileLoader<DreamCodeLockAccess>.SaveFile(temporary, m_DreamAccess, error);
		if (saved)
			saved = CopyFile(temporary, path);
		if (FileExist(temporary))
			DeleteFile(temporary);
		if (!saved)
		{
			m_DreamAccessReady = false;
			Print("[MeFriendos Code Lock] Access data could not be saved. " + error);
		}
		return saved;
	}

	void DreamLoadAccess()
	{
		string path = DreamAccessPath();
		if (path == "" || !FileExist(path))
			return;
		DreamCodeLockAccess loaded;
		string error;
		if (!JsonFileLoader<DreamCodeLockAccess>.LoadFile(path, loaded, error) || !loaded || loaded.Version != 1 || !loaded.Guests)
		{
			m_DreamAccessReady = false;
			Print("[MeFriendos Code Lock] Invalid access data; remembered access disabled. " + error);
			return;
		}
		if (loaded.CodeTag == GetLockPIN().Length() * 1000000 + GetLockPIN().ToInt())
			m_DreamAccess = loaded;
	}

	void DreamRemember(PlayerBase player)
	{
		if (!player || !player.GetIdentity() || !m_DreamAccessReady)
			return;
		string uid = player.GetIdentity().GetId();
		if (m_DreamAccess.Owner == "")
			m_DreamAccess.Owner = uid;
		else if (DreamCodeLockRules.Config.RememberAccess && m_DreamAccess.Guests.Find(uid) < 0 && !DreamOwner(player) && m_DreamAccess.Guests.Count() < DreamCodeLockRules.Config.MaxGuests)
			m_DreamAccess.Guests.Insert(uid);
		DreamSaveAccess();
	}

	bool DreamAcceptRequest(PlayerIdentity identity, int interval)
	{
		PlayerBase player = DreamCodeLockRules.Player(identity);
		if (!DreamCodeLockRules.CanUse(player, this) || !HasEnergy())
			return false;
		string key = identity.GetId() + ":" + interval.ToString();
		int next;
		int now = GetGame().GetTime();
		if (m_DreamRequests.Find(key, next) && now < next)
			return false;
		if (m_DreamRequests.Count() > 1000)
			m_DreamRequests.Clear();
		m_DreamRequests.Set(key, now + interval);
		return true;
	}

	void DreamUpdateInventory()
	{
		EntityAI host = GetHierarchyParent();
		if (!host || !DreamCodeLockRules.IsStorage(host))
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

	void DreamResetOwnerCode(PlayerBase player)
	{
		if (!DreamCodeLockRules.CanUse(player, this) || !DreamOwner(player) || IsLocked())
			return;
		m_DreamAccess.Guests.Clear();
		ResetPIN();
		DreamSaveAccess();
		DreamCodeLockRules.Log("code reset; all guests removed", player, this);
		DreamCodeLockRules.Notify(player, "#STR_DREAMCL_CODE_RESET");
	}

	void DreamClearGuests(PlayerBase player)
	{
		if (!DreamCodeLockRules.CanUse(player, this) || !DreamOwner(player))
			return;
		m_DreamAccess.Guests.Clear();
		DreamSaveAccess();
		DreamCodeLockRules.Notify(player, "#STR_DREAMCL_CLEARED");
		DreamCodeLockRules.Log("all guests removed", player, this);
	}

	void DreamRemove(PlayerBase player)
	{
		if (!DreamCodeLockRules.CanUse(player, this) || IsLocked() || !DreamMaySetCode(player))
			return;
		if (!m_DreamAccessReady)
			return;
		m_DreamRemoving = true;
		player.ServerDropEntity(this);
		m_DreamRemoving = false;
	}

	override bool HasValidParent()
	{
		if (!DigitalCodeLock_Bunker.Cast(this) && DreamCodeLockRules.IsStorage(GetHierarchyParent()))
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
		if (GetGame().IsServer() && !DigitalCodeLock_Bunker.Cast(this))
		{
			DreamReleaseInventory();
			m_DreamAccess = new DreamCodeLockAccess();
			DreamSaveAccess();
		}
		super.OnWasDetached(parent, slot_id);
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
		if (GetGame().IsServer() && DreamManaged())
		{
			if (rpc_type == ERPCs.RPC_CODE_LOCK_REQUEST && !DreamAcceptRequest(sender, DreamCodeLockRules.Config.AttemptIntervalMs))
				return;
			if (rpc_type == ERPCs.RPC_CODE_LOCK_UI_ACTION && !DreamAcceptRequest(sender, 100))
				return;
			if (rpc_type == ERPCs.RPC_CODE_LOCK_RESPONSE)
				return;
		}
		super.OnRPC(sender, rpc_type, ctx);
	}
};

modded class CodeLockComponent
{
	override void SetLockState(bool state, bool sync = true)
	{
		super.SetLockState(state, sync);
		DigitalCodeLock lock = DigitalCodeLock.Cast(m_Parent);
		if (lock && lock.DreamManaged())
			lock.DreamUpdateInventory();
	}

	override protected void CheckCodeRequest(string pin, PlayerIdentity identity)
	{
		DigitalCodeLock lock = DigitalCodeLock.Cast(m_Parent);
		if (!lock || !lock.DreamManaged())
		{
			super.CheckCodeRequest(pin, identity);
			return;
		}
		PlayerBase player = DreamCodeLockRules.Player(identity);
		if (!GetGame().IsServer() || !DreamCodeLockRules.CanUse(player, lock) || !lock.HasEnergy())
			return;
		bool success;
		if (DreamCodeLockRules.ValidCode(pin) && !HasBruteForceProtection())
		{
			if (!HasPIN())
			{
				// An owner keeps ownership while choosing a new code.
				if (lock.DreamMaySetCode(player))
					success = SetLockCode(pin);
			}
			else if (pin == GetLockPIN())
			{
				SetLockState(false);
				success = true;
			}
			else
			{
				HandleBruteForceProtectionServer();
				DreamCodeLockRules.Log("wrong code", player, lock);
			}
		}
		if (success)
		{
			lock.DreamRemember(player);
			DreamCodeLockRules.Log("code accepted", player, lock);
		}
		SyncAndMarkDirty();
		GetGame().RPCSingleParam(m_Parent, ERPCs.RPC_CODE_LOCK_RESPONSE, new Param1<bool>(success), true, identity);
	}
};
