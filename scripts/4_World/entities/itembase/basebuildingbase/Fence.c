modded class Fence
{
	protected bool m_DreamCheckingLock;

	override bool IsOpened()
	{
		return !m_DreamCheckingLock && super.IsOpened();
	}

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
