//! Opens and closes what a lock guards: a gate or the entrances of a tent. Server only.
class DreamCodeLockHost
{
	//! Unlocks, then opens the gate or the tent entrances.
	static void Open(DigitalCodeLock lock)
	{
		lock.SetLockState(false);
		Fence gate = Fence.Cast(lock.GetHierarchyParent());
		if (gate && gate.CanOpenFence())
			gate.OpenFence();
		TentBase tent = TentBase.Cast(lock.GetHierarchyParent());
		if (tent)
			tent.DreamSetEntrancesOpen(true);
	}

	//! Closes the gate or the tent entrances, then locks.
	static void Close(DigitalCodeLock lock)
	{
		Fence gate = Fence.Cast(lock.GetHierarchyParent());
		if (gate && gate.CanCloseFence())
			gate.CloseFence();
		TentBase tent = TentBase.Cast(lock.GetHierarchyParent());
		if (tent)
			tent.DreamSetEntrancesOpen(false);
		lock.SetLockState(true);
	}
};
