// Made by PapaGordon
modded class ItemBase
{
	bool DreamStorageLocked()
	{
		if (!DreamCodeLockRules.IsStorage(this))
			return false;
		DigitalCodeLock lock = DreamCodeLockRules.Find(this);
		return lock && lock.DreamManaged() && lock.IsLocked();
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

	override bool CanPutIntoHands(EntityAI parent)
	{
		return !(DreamCodeLockRules.IsStorage(this) && DreamCodeLockRules.Find(this)) && super.CanPutIntoHands(parent);
	}

	override bool CanPutInCargo(EntityAI parent)
	{
		return !(DreamCodeLockRules.IsStorage(this) && DreamCodeLockRules.Find(this)) && super.CanPutInCargo(parent);
	}

	override bool CanReceiveAttachment(EntityAI attachment, int slotId)
	{
		if (DreamCodeLockRules.Find(this) && (attachment.IsKindOf("ExpansionCodeLock") || attachment.IsKindOf("CombinationLock")))
			return false;
		if (DigitalCodeLock.Cast(attachment) && slotId == InventorySlots.GetSlotIdFromString(DreamCodeLockRules.SLOT))
			return DreamCodeLockRules.CanAttach(this) && super.CanReceiveAttachment(attachment, slotId);
		return !DreamStorageLocked() && super.CanReceiveAttachment(attachment, slotId);
	}

	override bool CanReleaseAttachment(EntityAI attachment)
	{
		return !DreamStorageLocked() && super.CanReleaseAttachment(attachment);
	}
};

modded class TentBase
{
#ifdef EXPANSIONMODBASEBUILDING
	// Expansion's tent UI asks this directly instead of the normal cargo check.
	override bool ExpansionIsLocked()
	{
		return DreamStorageLocked() || super.ExpansionIsLocked();
	}
#endif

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
};

modded class Barrel_ColorBase
{
	override bool CanReleaseCargo(EntityAI cargo)
	{
		return !DreamStorageLocked() && super.CanReleaseCargo(cargo);
	}

	override void Open()
	{
		if (!DreamStorageLocked())
			super.Open();
	}
};

modded class ActionToggleTentOpen
{
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		TentBase tent = TentBase.Cast(target.GetObject());
		if (!tent)
			tent = TentBase.Cast(target.GetParent());
		return (!tent || !tent.DreamStorageLocked()) && super.ActionCondition(player, target, item);
	}
	override void OnExecuteServer(ActionData action_data)
	{
		TentBase tent = TentBase.Cast(action_data.m_Target.GetObject());
		if (!tent)
			tent = TentBase.Cast(action_data.m_Target.GetParent());
		if (!tent || !tent.DreamStorageLocked())
			super.OnExecuteServer(action_data);
	}
};

modded class Fence
{
	override void CloseFence()
	{
		super.CloseFence();
		if (!GetGame().IsServer() || !DreamCodeLockRules.Config.AutoLockGates)
			return;
		DigitalCodeLock lock = GetCodeLock();
		if (lock && lock.DreamManaged() && lock.HasPIN() && lock.HasEnergy())
			lock.SetLockState(true);
	}
};
