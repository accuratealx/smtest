class DreamCodeLockLimit
{
	protected static const float NOTIFICATION_SECONDS = 5;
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

	static bool Reached(PlayerBase player)
	{
		int limit = DreamCodeLockRules.Settings.MaxLocksPerPlayer;
		if (limit <= 0 || !player || !player.GetIdentity())
			return false;
		if (DreamCodeLockRules.IsAdmin(player))
			return false;
		if (Count(player.GetIdentity().GetPlainId()) < limit)
			return false;
		NotificationSystem.SendNotificationToPlayerExtended(player, NOTIFICATION_SECONDS, "#DREAM_DIGITALCODELOCK_MESSAGE", "#DREAM_DIGITALCODELOCK_LIMIT");
		return true;
	}
};
