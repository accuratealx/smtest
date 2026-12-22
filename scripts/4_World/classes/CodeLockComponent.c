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
		if (DreamCodeLockRules.CanUse(player, lock) && lock.HasEnergy() && DreamCodeLockRules.ValidCode(pin))
			success = DreamCheckCode(lock, player, pin);
		SyncAndMarkDirty();
		GetGame().RPCSingleParam(m_Parent, ERPCs.RPC_CODE_LOCK_RESPONSE, new Param1<bool>(success), true, identity);
	}

	protected bool DreamCheckCode(DigitalCodeLock lock, PlayerBase player, string pin)
	{
		if (HasPIN() && DreamCodeLockKeypad.TakeCodeChange(lock, player))
		{
			if (!DreamChangeCode(lock, pin))
				return false;
			DreamCodeLockLog.AddForLock(player, DreamCodeLockLog.CHANGE_CODE, lock.GetHierarchyParent(), pin);
			return true;
		}
		if (HasBruteForceProtection())
			return false;
		if (!HasPIN())
		{
			if (lock.DreamOwnerId() == "" && DreamCodeLockLimit.Reached(player))
			{
				// Logged before the drop, which detaches the lock from its tent or gate.
				DreamCodeLockLog.AddForLock(player, DreamCodeLockLog.LIMIT_REACHED, lock.GetHierarchyParent());
				lock.DreamDropAt(player);
				return true;
			}
			if (!lock.DreamMaySetCode(player) || !SetLockCode(pin))
				return false;
			lock.DreamRemember(player);
			DreamCodeLockHost.Close(lock);
			DreamCodeLockLog.AddForLock(player, DreamCodeLockLog.SET_CODE, lock.GetHierarchyParent(), pin);
			return true;
		}
		if (pin != GetLockPIN())
		{
			HandleBruteForceProtectionServer();
			DreamCodeLockLog.AddForLock(player, DreamCodeLockLog.WRONG_CODE, lock.GetHierarchyParent(), pin);
			return false;
		}
		lock.DreamRemember(player);
		DreamCodeLockHost.Open(lock);
		DreamCodeLockLog.AddForLock(player, DreamCodeLockLog.OPEN, lock.GetHierarchyParent());
		return true;
	}

	protected bool DreamChangeCode(DigitalCodeLock lock, string pin)
	{
		bool locked = IsLocked();
		if (!SetLockCode(pin))
			return false;
		if (!locked)
			SetLockState(false);
		lock.DreamClearGuests();
		return true;
	}
};
