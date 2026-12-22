class DreamCodeLockHost
{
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
