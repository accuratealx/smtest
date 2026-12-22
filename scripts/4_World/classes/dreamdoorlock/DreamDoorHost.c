class DreamDoorHost
{
	static bool CanAttach(DreamDoorTarget door)
	{
		Building host = door.Host;
		if (door.Registered() || door.IsLocked() || host.CanUseConstruction() || Land_Underground_EntranceBase.Cast(host))
			return false;
		GameInventory inventory = host.GetInventory();
		return !inventory || !inventory.HasAttachmentSlot(InventorySlots.GetSlotIdFromString(DreamCodeLockRules.SLOT));
	}

	static void Attach(PlayerBase player, DigitalCodeLock lock, DreamDoorTarget door)
	{
		string uid = player.GetIdentity().GetPlainId();
		if (DreamCodeLockLimit.Reached(player))
		{
			DreamCodeLockLog.AddForDoor(player, DreamCodeLockLog.LIMIT_REACHED, door.Host);
			return;
		}
		DreamDoorLock record = new DreamDoorLock();
		record.Type = door.Host.GetType();
		record.Position = door.Host.GetPosition();
		record.Door = door.Door;
		record.Owner = uid;
		Battery9V battery = lock.GetBattery();
		if (battery)
			record.Battery = battery.GetCompEM().GetEnergy();
		lock.DeleteSafe();
		DreamDoorLocks.Set(record);
		DreamDoorKeypad.Start(player, door, DreamDoorKeypad.SET_CODE);
	}

	static void Open(DreamDoorTarget door, DreamDoorLock record)
	{
		record.Locked = false;
		DreamDoorLocks.Save(record);
		if (door.IsLocked())
			door.Host.UnlockDoor(door.Door, false);
		door.Host.OpenDoor(door.Door);
	}

	static void Close(DreamDoorTarget door, DreamDoorLock record)
	{
		record.Locked = true;
		DreamDoorLocks.Save(record);
		if (door.Host.IsDoorClosed(door.Door))
			door.Host.LockDoor(door.Door);
		else if (door.IsOpen())
			door.Host.CloseDoor(door.Door);
	}

	static void Remove(PlayerBase player, DreamDoorTarget door)
	{
		DreamDoorLock record = DreamDoorLocks.Get(door.Id);
		if (!record)
			return;
		if (door.IsLocked())
			door.Host.UnlockDoor(door.Door, false);
		DreamDoorLocks.Remove(door.Id);
		DreamCodeLockLog.AddForDoor(player, DreamCodeLockLog.REMOVE, door.Host);
		DigitalCodeLock lock = DigitalCodeLock.Cast(GetGame().CreateObjectEx("DigitalCodeLock", player.GetPosition(), ECE_PLACE_ON_SURFACE));
		if (!lock)
			return;
		lock.StartItemSoundServer(SoundConstants.ITEM_DIGITAL_LOCK_UNLOCK, 0);
		if (record.Battery < 0)
			return;
		Battery9V battery = Battery9V.Cast(lock.GetInventory().CreateAttachment("Battery9V"));
		if (battery)
			battery.GetCompEM().SetEnergy(record.Battery);
	}
};
