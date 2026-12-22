class DreamCodeLockRules
{
	static const string SLOT = "Att_CodeLock";
	static const int RPC_OPEN_KEYPAD = 30350;
	static const int RPC_ADMIN = 30351;
	static const int RPC_DOOR_INFO = 30352;
	static const int RPC_OPEN_DOOR_KEYPAD = 30353;
	static const string ROOT_DIRECTORY = "$profile:Dream";
	static const string DIRECTORY = "$profile:Dream/DigitalCodeLock";
	static const string LOCKS_DIRECTORY = "$profile:Dream/DigitalCodeLock/Locks";
	static const string SETTINGS_FILE = "$profile:Dream/DigitalCodeLock/Settings.json";
	static const string DOORS_DIRECTORY = "$profile:Dream/DigitalCodeLock/Doors";
	static ref DreamCodeLockSettings Settings = new DreamCodeLockSettings();
	static bool ClientAdmin;
	protected static bool s_DirectoriesReady;

	static bool CreateDirectories()
	{
		if (s_DirectoriesReady || !GetGame().IsServer())
			return s_DirectoriesReady;
		array<string> directories = {ROOT_DIRECTORY, DIRECTORY, LOCKS_DIRECTORY, DOORS_DIRECTORY};
		foreach (string directory : directories)
		{
			if (!FileExist(directory))
				MakeDirectory(directory);
		}
		s_DirectoriesReady = FileExist(LOCKS_DIRECTORY) && FileExist(DOORS_DIRECTORY);
		return s_DirectoriesReady;
	}

	static void LoadSettings()
	{
		CreateDirectories();
		string error;
		if (!FileExist(SETTINGS_FILE))
		{
			if (!JsonFileLoader<DreamCodeLockSettings>.SaveFile(SETTINGS_FILE, Settings, error))
				ErrorEx("DreamDigitalCodeLock: settings could not be saved. " + error);
			return;
		}
		DreamCodeLockSettings loaded;
		if (!JsonFileLoader<DreamCodeLockSettings>.LoadFile(SETTINGS_FILE, loaded, error) || !loaded || !loaded.Admins)
		{
			ErrorEx("DreamDigitalCodeLock: invalid settings, defaults used. " + error);
			return;
		}
		Settings = loaded;
	}

	static bool IsAdmin(PlayerBase player)
	{
		if (!GetGame().IsServer())
			return ClientAdmin;
		return player && player.GetIdentity() && Settings.Admins.Find(player.GetIdentity().GetPlainId()) >= 0;
	}

	static bool IsLockableTent(EntityAI host)
	{
		return TentBase.Cast(host) && host.GetInventory().HasAttachmentSlot(InventorySlots.GetSlotIdFromString(SLOT));
	}

	static bool CanAttach(EntityAI host)
	{
		if (!IsLockableTent(host) || host.GetHierarchyParent() || host.IsRuined() || Find(host))
			return false;
		TentBase tent = TentBase.Cast(host);
		return !tent || tent.GetState() == TentBase.PITCHED;
	}

	static DigitalCodeLock Find(Object target)
	{
		DigitalCodeLock lock = DigitalCodeLock.Cast(target);
		if (lock)
			return lock;
		EntityAI host = EntityAI.Cast(target);
		if (!host)
			return null;
		return DigitalCodeLock.Cast(host.FindAttachmentBySlotName(SLOT));
	}

	static EntityAI TargetHost(ActionTarget target)
	{
		if (!target)
			return null;
		EntityAI host = EntityAI.Cast(target.GetObject());
		if (!IsLockableTent(host) && !Fence.Cast(host) && !DigitalCodeLock.Cast(host))
			host = EntityAI.Cast(target.GetParent());
		return host;
	}

	static DigitalCodeLock TargetLock(ActionTarget target)
	{
		return Find(TargetHost(target));
	}

	static bool HasLineOfSight(PlayerBase player, EntityAI host)
	{
		vector start = player.GetPosition() + Vector(0, 1.5, 0);
		vector end = host.GetPosition() + Vector(0, 0.5, 0);
		RaycastRVParams ray = new RaycastRVParams(start, end, player);
		ray.with = host;
		ray.sorted = true;
		array<ref RaycastRVResult> hits = new array<ref RaycastRVResult>();
		DayZPhysics.RaycastRVProxy(ray, hits);
		foreach (RaycastRVResult hit : hits)
		{
			if (hit.obj == host || hit.parent == host)
				return true;
			if (hit.obj || hit.parent)
				return false;
		}
		return true;
	}

	static bool ValidCode(string pin)
	{
		if (pin.Length() < 4 || pin.Length() > 6)
			return false;
		for (int i = 0; i < pin.Length(); i++)
		{
			if ("0123456789".IndexOf(pin.Substring(i, 1)) < 0)
				return false;
		}
		return true;
	}

	static PlayerBase Player(PlayerIdentity identity)
	{
		if (!identity)
			return null;
		return PlayerBase.Cast(identity.GetPlayer());
	}

	static bool CanUse(PlayerBase player, DigitalCodeLock lock)
	{
		return player && player.GetIdentity() && player.IsAlive() && !player.IsUnconscious() && !player.IsRestrained() && !player.IsInVehicle() && lock && lock.DreamManaged() && !lock.IsRuined() && InReach(player, lock.GetHierarchyParent()) && HasLineOfSight(player, lock.GetHierarchyParent());
	}

	static bool InReach(PlayerBase player, EntityAI host)
	{
		if (!player || !host)
			return false;
		vector bounds[2];
		host.GetCollisionBox(bounds);
		vector minimum = bounds[0];
		vector maximum = bounds[1];
		vector relativePosition = host.WorldToModel(player.GetPosition());
		vector nearest;
		for (int axis = 0; axis < 3; axis++)
			nearest[axis] = Math.Clamp(relativePosition[axis], minimum[axis], maximum[axis]);
		return vector.Distance(player.GetPosition(), host.ModelToWorld(nearest)) <= 3.0;
	}

	static void Notify(PlayerBase player, string message)
	{
		if (player && player.GetIdentity())
			player.RPCSingleParam(ERPCs.RPC_USER_ACTION_MESSAGE, new Param1<string>(message), true, player.GetIdentity());
	}
};
