class DreamDoorHost
{
	protected static const string VEHICLE_HULL_NAMES[6] = {"wreck", "land_train_", "staticobj_train_", "land_ship_", "land_boat_", "patrolboat"};

	static bool CanAttach(DreamDoorTarget door)
	{
		Building host = door.Host;
		if (door.Registered() || door.IsLocked() || host.CanUseConstruction() || Land_Underground_EntranceBase.Cast(host) || IsVehicleHull(host))
			return false;
		GameInventory inventory = host.GetInventory();
		return !inventory || !inventory.HasAttachmentSlot(DreamCodeLockRules.SlotId());
	}

	// Most wrecks have no script class (scripts declare only a few), so the
	// config class name is the one thing they share. Only new locks are refused.
	private static bool IsVehicleHull(Building host)
	{
		string type = host.GetType();
		type.ToLower();
		foreach (string name : VEHICLE_HULL_NAMES)
		{
			if (type.Contains(name))
				return true;
		}
		return false;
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
		door.Unlock();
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
		door.Unlock();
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
