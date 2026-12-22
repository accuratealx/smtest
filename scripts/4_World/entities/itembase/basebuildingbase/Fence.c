modded class Fence
{
	override void CloseFence()
	{
		super.CloseFence();
		if (!GetGame().IsServer())
			return;
		DigitalCodeLock lock = GetCodeLock();
		if (lock && lock.DreamManaged() && lock.HasPIN() && lock.HasEnergy())
			lock.SetLockState(true);
	}
};
