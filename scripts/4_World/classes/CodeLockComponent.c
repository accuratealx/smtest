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
		if (!GetGame().IsServer())
			return;
		bool success;
		// A rejected request still gets an answer, otherwise the keypad hangs.
		if (DreamCodeLockRules.CanUse(player, lock) && lock.HasEnergy() && DreamCodeLockRules.ValidCode(pin) && !HasBruteForceProtection())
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
				HandleBruteForceProtectionServer();
		}
		if (success)
			lock.DreamRemember(player);
		SyncAndMarkDirty();
		GetGame().RPCSingleParam(m_Parent, ERPCs.RPC_CODE_LOCK_RESPONSE, new Param1<bool>(success), true, identity);
	}
};
