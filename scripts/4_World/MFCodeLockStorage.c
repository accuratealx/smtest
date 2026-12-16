// Made by PapaGordon
modded class ItemBase
{
	bool MFStorageLocked()
	{
		if (!MFCodeLockRules.IsStorage(this))
			return false;
		DigitalCodeLock lock = MFCodeLockRules.Find(this);
		return lock && lock.MFManaged() && lock.IsLocked();
	}

	override bool CanDisplayCargo()
	{
		return !MFStorageLocked() && super.CanDisplayCargo();
	}

	override bool CanReceiveItemIntoCargo(EntityAI item)
	{
		return !MFStorageLocked() && super.CanReceiveItemIntoCargo(item);
	}

	override bool CanReleaseCargo(EntityAI cargo)
	{
		return !MFStorageLocked() && super.CanReleaseCargo(cargo);
	}

	override bool CanPutIntoHands(EntityAI parent)
	{
		return !(MFCodeLockRules.IsStorage(this) && MFCodeLockRules.Find(this)) && super.CanPutIntoHands(parent);
	}

	override bool CanPutInCargo(EntityAI parent)
	{
		return !(MFCodeLockRules.IsStorage(this) && MFCodeLockRules.Find(this)) && super.CanPutInCargo(parent);
	}

	override bool CanReceiveAttachment(EntityAI attachment, int slotId)
	{
		if (MFCodeLockRules.Find(this) && (attachment.IsKindOf("ExpansionCodeLock") || attachment.IsKindOf("CombinationLock")))
			return false;
		if (DigitalCodeLock.Cast(attachment) && slotId == InventorySlots.GetSlotIdFromString(MFCodeLockRules.SLOT))
			return MFCodeLockRules.CanAttach(this) && super.CanReceiveAttachment(attachment, slotId);
		return !MFStorageLocked() && super.CanReceiveAttachment(attachment, slotId);
	}

	override bool CanReleaseAttachment(EntityAI attachment)
	{
		return !MFStorageLocked() && super.CanReleaseAttachment(attachment);
	}
};

modded class TentBase
{
#ifdef EXPANSIONMODBASEBUILDING
	// Expansion's tent UI asks this directly instead of the normal cargo check.
	override bool ExpansionIsLocked()
	{
		return MFStorageLocked() || super.ExpansionIsLocked();
	}
#endif

	override void Pitch(bool update_navmesh, bool init = false)
	{
		super.Pitch(update_navmesh, init);
		DigitalCodeLock lock = MFCodeLockRules.Find(this);
		if (lock)
			lock.MFUpdateInventory();
	}

	override bool CanDisplayCargo()
	{
		return !MFStorageLocked() && super.CanDisplayCargo();
	}
};

modded class Barrel_ColorBase
{
	override bool CanReleaseCargo(EntityAI cargo)
	{
		return !MFStorageLocked() && super.CanReleaseCargo(cargo);
	}

	override void Open()
	{
		if (!MFStorageLocked())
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
		return (!tent || !tent.MFStorageLocked()) && super.ActionCondition(player, target, item);
	}
	override void OnExecuteServer(ActionData action_data)
	{
		TentBase tent = TentBase.Cast(action_data.m_Target.GetObject());
		if (!tent)
			tent = TentBase.Cast(action_data.m_Target.GetParent());
		if (!tent || !tent.MFStorageLocked())
			super.OnExecuteServer(action_data);
	}
};

modded class Fence
{
	override void CloseFence()
	{
		super.CloseFence();
		if (!GetGame().IsServer() || !MFCodeLockRules.Config.AutoLockGates)
			return;
		DigitalCodeLock lock = GetCodeLock();
		if (lock && lock.MFManaged() && lock.HasPIN() && lock.HasEnergy())
			lock.SetLockState(true);
	}
};
