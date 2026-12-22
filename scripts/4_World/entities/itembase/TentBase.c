modded class TentBase
{
	//! True while a code lock of this mod on the tent is locked.
	bool DreamStorageLocked()
	{
		DigitalCodeLock lock = DreamCodeLockRules.Find(this);
		return lock && lock.DreamManaged() && lock.IsLocked();
	}

	override void Pitch(bool update_navmesh, bool init = false)
	{
		super.Pitch(update_navmesh, init);
		DigitalCodeLock lock = DreamCodeLockRules.Find(this);
		if (lock)
			lock.DreamUpdateInventory();
	}

	override bool CanDisplayCargo()
	{
		return !DreamStorageLocked() && super.CanDisplayCargo();
	}

	override bool CanReceiveItemIntoCargo(EntityAI item)
	{
		return !DreamStorageLocked() && super.CanReceiveItemIntoCargo(item);
	}

	override bool CanReleaseCargo(EntityAI cargo)
	{
		return !DreamStorageLocked() && super.CanReleaseCargo(cargo);
	}

	override bool CanReceiveAttachment(EntityAI attachment, int slotId)
	{
		if (DigitalCodeLock.Cast(attachment) && slotId == InventorySlots.GetSlotIdFromString(DreamCodeLockRules.SLOT))
			return DreamCodeLockRules.CanAttach(this) && super.CanReceiveAttachment(attachment, slotId);
		return !DreamStorageLocked() && super.CanReceiveAttachment(attachment, slotId);
	}

	override bool CanReleaseAttachment(EntityAI attachment)
	{
		return !DreamStorageLocked() && super.CanReleaseAttachment(attachment);
	}
};
