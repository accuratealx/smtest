modded class Fence
{
	// True while vanilla checks a code lock attachment, so an open gate takes the lock.
	protected bool m_DreamCheckingLock;

	override bool IsOpened()
	{
		return !m_DreamCheckingLock && super.IsOpened();
	}

	// Vanilla wants a closed gate for a code lock; setting the first code closes it anyway.
	override bool CanReceiveAttachment(EntityAI attachment, int slotId)
	{
		if (!DigitalCodeLock.Cast(attachment) || DigitalCodeLock_Bunker.Cast(attachment))
			return super.CanReceiveAttachment(attachment, slotId);
		m_DreamCheckingLock = true;
		bool canReceive = super.CanReceiveAttachment(attachment, slotId);
		m_DreamCheckingLock = false;
		return canReceive;
	}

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
