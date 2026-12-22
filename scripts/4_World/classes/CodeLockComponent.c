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
		if (!GetGame().IsServer())
			return;
		PlayerBase player = DreamCodeLockRules.Player(identity);
		bool success;
		// A rejected request still gets an answer, otherwise the keypad hangs.
		if (DreamCodeLockRules.CanUse(player, lock) && lock.HasEnergy() && DreamCodeLockRules.ValidCode(pin))
			success = DreamCheckCode(lock, player, pin);
		SyncAndMarkDirty();
		GetGame().RPCSingleParam(m_Parent, ERPCs.RPC_CODE_LOCK_RESPONSE, new Param1<bool>(success), true, identity);
	}

	//! A code from the keypad: the owner's new code, the first code, or an attempt to open.
	protected bool DreamCheckCode(DigitalCodeLock lock, PlayerBase player, string pin)
	{
		if (HasPIN() && DreamCodeLockKeypad.TakeCodeChange(lock, player))
			return DreamChangeCode(lock, player, pin);
		if (HasBruteForceProtection())
			return false;
		if (!HasPIN())
		{
			if (!lock.DreamMaySetCode(player) || !SetLockCode(pin))
				return false;
			// The one who sets the first code becomes the owner; the lock shuts at once.
			lock.DreamRemember(player);
			DreamCodeLockHost.Close(lock);
			return true;
		}
		if (pin != GetLockPIN())
		{
			HandleBruteForceProtectionServer();
			return false;
		}
		lock.DreamRemember(player);
		DreamCodeLockHost.Open(lock);
		return true;
	}

	protected bool DreamChangeCode(DigitalCodeLock lock, PlayerBase player, string pin)
	{
		// SetLockCode always locks; keep an open gate or tent open.
		bool locked = IsLocked();
		if (!SetLockCode(pin))
			return false;
		if (!locked)
			SetLockState(false);
		lock.DreamClearGuests();
		DreamCodeLockRules.Notify(player, "#DREAM_DIGITALCODELOCK_CODE_CHANGED");
		return true;
	}
};
