modded class TentBase
{
	bool DreamStorageLocked()
	{
		DigitalCodeLock lock = DreamCodeLockRules.Find(this);
		return lock && lock.DreamManaged() && lock.IsLocked();
	}

	void DreamSetEntrancesOpen(bool open)
	{
		for (int i = 0; i < m_ToggleAnimations.Count(); i++)
		{
			ToggleAnimations toggle = m_ToggleAnimations.GetKey(i);
			string selection = toggle.GetToggleOff();
			selection.ToLower();
			bool closed = (m_OpeningMask & toggle.GetOpeningBit()) != 0;
			if (DreamIsEntrance(toggle) && closed == open && CanToggleAnimations(selection))
				ToggleAnimation(selection);
		}
	}

	bool DreamToggleBlocked(string selection)
	{
		DigitalCodeLock lock = DreamCodeLockRules.Find(this);
		if (!lock || !lock.DreamManaged())
			return false;
		return lock.IsLocked() || DreamIsEntranceSelection(selection);
	}

	// The part is a tent proxy; its component names are the toggle selections, open or closed.
	bool DreamIsEntrancePart(Object part, int componentIndex)
	{
		if (!part || componentIndex < 0)
			return false;
		array<string> names = new array<string>();
		part.GetActionComponentNameList(componentIndex, names);
		for (int i = 0; i < m_ToggleAnimations.Count(); i++)
		{
			ToggleAnimations toggle = m_ToggleAnimations.GetKey(i);
			if (!DreamIsEntrance(toggle))
				continue;
			string closedSelection = toggle.GetToggleOn();
			closedSelection.ToLower();
			string openSelection = toggle.GetToggleOff();
			openSelection.ToLower();
			if (names.Find(closedSelection) >= 0 || names.Find(openSelection) >= 0)
				return true;
		}
		return false;
	}

	protected bool DreamIsEntrance(ToggleAnimations toggle)
	{
		string selection = toggle.GetToggleOff();
		selection.ToLower();
		return DreamIsEntranceSelection(selection);
	}

	protected bool DreamIsEntranceSelection(string selection)
	{
		return selection.Contains("entrance") || selection.Contains("door");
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

	override bool CanDisplayAttachmentSlot(int slot_id)
	{
		return !DreamStorageLocked() && super.CanDisplayAttachmentSlot(slot_id);
	}

	override bool CanDisplayAttachmentCategory(string category_name)
	{
		return !DreamStorageLocked() && super.CanDisplayAttachmentCategory(category_name);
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
		if (DigitalCodeLock.Cast(attachment) && slotId == DreamCodeLockRules.SlotId())
			return DreamCodeLockRules.CanAttach(this) && super.CanReceiveAttachment(attachment, slotId);
		return !DreamStorageLocked() && super.CanReceiveAttachment(attachment, slotId);
	}

	override bool CanReleaseAttachment(EntityAI attachment)
	{
		return !DreamStorageLocked() && super.CanReleaseAttachment(attachment);
	}
};
