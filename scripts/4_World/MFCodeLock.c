// Made by PapaGordon
modded class DigitalCodeLock
{
	protected ref MFCodeLockAccess m_MFAccess = new MFCodeLockAccess();
	protected ref map<string, int> m_MFRequests = new map<string, int>();
	protected bool m_MFRemoving;
	protected bool m_MFAccessReady = true;
	protected EntityAI m_MFInventoryHost;

	bool MFManaged()
	{
		return !DigitalCodeLock_Bunker.Cast(this) && GetHierarchyParent() && (Fence.Cast(GetHierarchyParent()) || MFCodeLockRules.IsStorage(GetHierarchyParent()));
	}

	override void SetActions()
	{
		super.SetActions();
		AddAction(MFCodeLockAttachAction);
	}

	bool MFOwner(PlayerBase player)
	{
		return player && player.GetIdentity() && m_MFAccessReady && m_MFAccess.Owner != "" && m_MFAccess.Owner == player.GetIdentity().GetId();
	}

	bool MFAllowed(PlayerBase player)
	{
		if (!player || !player.GetIdentity() || !m_MFAccessReady)
			return false;
		return MFOwner(player) || m_MFAccess.Guests.Find(player.GetIdentity().GetId()) >= 0;
	}

	bool MFMaySetCode(PlayerBase player)
	{
		return m_MFAccessReady && (m_MFAccess.Owner == "" || MFOwner(player));
	}

	string MFAccessPath()
	{
		int a, b, c, d;
		GetPersistentID(a, b, c, d);
		if (a == 0 && b == 0 && c == 0 && d == 0)
			return "";
		return MFCodeLockRules.DIRECTORY + "/" + a.ToString() + "_" + b.ToString() + "_" + c.ToString() + "_" + d.ToString() + ".json";
	}

	bool MFSaveAccess()
	{
		if (!GetGame().IsServer() || !m_MFAccessReady)
			return false;
		string path = MFAccessPath();
		if (path == "")
			return true; // Newly spawned items get their persistent ID on the first save.
		MFCodeLockRules.Load();
		m_MFAccess.CodeTag = GetLockPIN().Length() * 1000000 + GetLockPIN().ToInt();
		string temporary = path + ".tmp";
		string error;
		bool saved = JsonFileLoader<MFCodeLockAccess>.SaveFile(temporary, m_MFAccess, error);
		if (saved)
			saved = CopyFile(temporary, path);
		if (FileExist(temporary))
			DeleteFile(temporary);
		if (!saved)
		{
			m_MFAccessReady = false;
			Print("[MeFriendos Code Lock] Access data could not be saved. " + error);
		}
		return saved;
	}

	void MFLoadAccess()
	{
		string path = MFAccessPath();
		if (path == "" || !FileExist(path))
			return;
		MFCodeLockAccess loaded;
		string error;
		if (!JsonFileLoader<MFCodeLockAccess>.LoadFile(path, loaded, error) || !loaded || loaded.Version != 1 || !loaded.Guests)
		{
			m_MFAccessReady = false;
			Print("[MeFriendos Code Lock] Invalid access data; remembered access disabled. " + error);
			return;
		}
		if (loaded.CodeTag == GetLockPIN().Length() * 1000000 + GetLockPIN().ToInt())
			m_MFAccess = loaded;
	}

	void MFRemember(PlayerBase player)
	{
		if (!player || !player.GetIdentity() || !m_MFAccessReady)
			return;
		string uid = player.GetIdentity().GetId();
		if (m_MFAccess.Owner == "")
			m_MFAccess.Owner = uid;
		else if (MFCodeLockRules.Config.RememberAccess && m_MFAccess.Guests.Find(uid) < 0 && !MFOwner(player) && m_MFAccess.Guests.Count() < MFCodeLockRules.Config.MaxGuests)
			m_MFAccess.Guests.Insert(uid);
		MFSaveAccess();
	}

	bool MFAcceptRequest(PlayerIdentity identity, int interval)
	{
		PlayerBase player = MFCodeLockRules.Player(identity);
		if (!MFCodeLockRules.CanUse(player, this) || !HasEnergy())
			return false;
		string key = identity.GetId() + ":" + interval.ToString();
		int next;
		int now = GetGame().GetTime();
		if (m_MFRequests.Find(key, next) && now < next)
			return false;
		if (m_MFRequests.Count() > 1000)
			m_MFRequests.Clear();
		m_MFRequests.Set(key, now + interval);
		return true;
	}

	void MFUpdateInventory()
	{
		EntityAI host = GetHierarchyParent();
		if (!host || !MFCodeLockRules.IsStorage(host))
			return;
		if (IsLocked())
		{
			if (!m_MFInventoryHost || !host.GetInventory().IsInventoryLockedForLockType(HIDE_INV_FROM_SCRIPT))
			{
				host.GetInventory().LockInventory(HIDE_INV_FROM_SCRIPT);
				m_MFInventoryHost = host;
			}
		}
		else
			MFReleaseInventory();
	}

	void MFReleaseInventory()
	{
		if (m_MFInventoryHost)
		{
			GameInventory inventory = m_MFInventoryHost.GetInventory();
			if (inventory && inventory.IsInventoryLockedForLockType(HIDE_INV_FROM_SCRIPT))
				inventory.UnlockInventory(HIDE_INV_FROM_SCRIPT);
			m_MFInventoryHost = null;
		}
	}

	void MFResetOwnerCode(PlayerBase player)
	{
		if (!MFCodeLockRules.CanUse(player, this) || !MFOwner(player) || IsLocked())
			return;
		m_MFAccess.Guests.Clear();
		ResetPIN();
		MFSaveAccess();
		MFCodeLockRules.Log("code reset; all guests removed", player, this);
		MFCodeLockRules.Notify(player, "#STR_MFCL_CODE_RESET");
	}

	void MFClearGuests(PlayerBase player)
	{
		if (!MFCodeLockRules.CanUse(player, this) || !MFOwner(player))
			return;
		m_MFAccess.Guests.Clear();
		MFSaveAccess();
		MFCodeLockRules.Notify(player, "#STR_MFCL_CLEARED");
		MFCodeLockRules.Log("all guests removed", player, this);
	}

	void MFRemove(PlayerBase player)
	{
		if (!MFCodeLockRules.CanUse(player, this) || IsLocked() || !MFMaySetCode(player))
			return;
		if (!m_MFAccessReady)
			return;
		m_MFRemoving = true;
		player.ServerDropEntity(this);
		m_MFRemoving = false;
	}

	override bool HasValidParent()
	{
		if (!DigitalCodeLock_Bunker.Cast(this) && MFCodeLockRules.IsStorage(GetHierarchyParent()))
			return true;
		return super.HasValidParent();
	}

	override bool CanDetachAttachment(EntityAI parent)
	{
		if (MFManaged() && (HasPIN() || m_MFAccess.Owner != "" || !m_MFAccessReady))
			return m_MFRemoving && !IsLocked();
		return super.CanDetachAttachment(parent);
	}

	override bool CanReleaseAttachment(EntityAI attachment)
	{
		if (MFManaged() && HasPIN())
			return false;
		return super.CanReleaseAttachment(attachment);
	}

	override void EEDelete(EntityAI parent)
	{
		MFReleaseInventory();
		super.EEDelete(parent);
	}

	override void OnWasDetached(EntityAI parent, int slot_id)
	{
		if (GetGame().IsServer() && !DigitalCodeLock_Bunker.Cast(this))
		{
			MFReleaseInventory();
			m_MFAccess = new MFCodeLockAccess();
			MFSaveAccess();
		}
		super.OnWasDetached(parent, slot_id);
	}

	override void OnStoreSave(ParamsWriteContext ctx)
	{
		super.OnStoreSave(ctx);
		if (MFManaged())
			MFSaveAccess();
	}

	override void AfterStoreLoad()
	{
		super.AfterStoreLoad();
		if (GetGame().IsServer() && !DigitalCodeLock_Bunker.Cast(this))
			MFLoadAccess();
		MFUpdateInventory();
	}

	override void OnVariablesSynchronized()
	{
		super.OnVariablesSynchronized();
		MFUpdateInventory();
	}

	override void OnRPC(PlayerIdentity sender, int rpc_type, ParamsReadContext ctx)
	{
		if (GetGame().IsServer() && MFManaged())
		{
			if (rpc_type == ERPCs.RPC_CODE_LOCK_REQUEST && !MFAcceptRequest(sender, MFCodeLockRules.Config.AttemptIntervalMs))
				return;
			if (rpc_type == ERPCs.RPC_CODE_LOCK_UI_ACTION && !MFAcceptRequest(sender, 100))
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
		if (lock && lock.MFManaged())
			lock.MFUpdateInventory();
	}

	override protected void CheckCodeRequest(string pin, PlayerIdentity identity)
	{
		DigitalCodeLock lock = DigitalCodeLock.Cast(m_Parent);
		if (!lock || !lock.MFManaged())
		{
			super.CheckCodeRequest(pin, identity);
			return;
		}
		PlayerBase player = MFCodeLockRules.Player(identity);
		if (!GetGame().IsServer() || !MFCodeLockRules.CanUse(player, lock) || !lock.HasEnergy())
			return;
		bool success;
		if (MFCodeLockRules.ValidCode(pin) && !HasBruteForceProtection())
		{
			if (!HasPIN())
			{
				// An owner keeps ownership while choosing a new code.
				if (lock.MFMaySetCode(player))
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
				MFCodeLockRules.Log("wrong code", player, lock);
			}
		}
		if (success)
		{
			lock.MFRemember(player);
			MFCodeLockRules.Log("code accepted", player, lock);
		}
		SyncAndMarkDirty();
		GetGame().RPCSingleParam(m_Parent, ERPCs.RPC_CODE_LOCK_RESPONSE, new Param1<bool>(success), true, identity);
	}
};
