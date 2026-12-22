class DreamCodeLockLimit
{
	protected static ref array<DigitalCodeLock> s_Locks = new array<DigitalCodeLock>();

	static void Track(DigitalCodeLock lock, bool hasOwner)
	{
		int index = s_Locks.Find(lock);
		if (hasOwner && index < 0)
			s_Locks.Insert(lock);
		else if (!hasOwner && index >= 0)
			s_Locks.Remove(index);
	}

	static int Count(string uid)
	{
		int count = DreamDoorLocks.CountOwned(uid);
		foreach (DigitalCodeLock lock : s_Locks)
		{
			if (lock && lock.DreamOwnerId() == uid)
				count++;
		}
		return count;
	}

	static bool Reached(PlayerBase player, string target)
	{
		int limit = DreamCodeLockRules.Settings.MaxLocksPerPlayer;
		#ifdef DIAG
		Print("DreamDigitalCodeLock: limit check " + target + ", limit " + limit.ToString());
		#endif
		if (limit <= 0 || !player || !player.GetIdentity())
			return false;
		#ifdef DIAG
		Print("DreamDigitalCodeLock: " + target + ", limit " + limit.ToString() + ", locks " + Count(player.GetIdentity().GetPlainId()).ToString() + ", admin " + DreamCodeLockRules.IsAdmin(player).ToString());
		#endif
		#ifndef DIAG
		if (DreamCodeLockRules.IsAdmin(player))
			return false;
		#endif
		if (Count(player.GetIdentity().GetPlainId()) < limit)
			return false;
		NotificationSystem.SendNotificationToPlayerExtended(player, 5, "#DREAM_DIGITALCODELOCK_MESSAGE", "#DREAM_DIGITALCODELOCK_LIMIT");
		return true;
	}
};
