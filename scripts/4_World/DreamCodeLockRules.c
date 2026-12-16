// Made by PapaGordon
class DreamCodeLockConfig
{
	int Version = 1;
	bool RememberAccess = true;
	bool AutoLockGates = true;
	bool LogAccess = true;
	int MaxGuests = 100;
	int AttemptIntervalMs = 1500;
	ref array<string> StorageTypes = {"MediumTent", "LargeTent", "CarTent", "PartyTent", "WoodenCrate", "SeaChest", "Barrel_ColorBase"};

	void Validate()
	{
		MaxGuests = Math.Clamp(MaxGuests, 0, 500);
		AttemptIntervalMs = Math.Clamp(AttemptIntervalMs, 500, 10000);
		if (!StorageTypes)
			StorageTypes = new array<string>();
	}
};

class DreamCodeLockAccess
{
	int Version = 1;
	string Owner;
	int CodeTag;
	ref array<string> Guests = new array<string>();
};

class DreamCodeLockRules
{
	static const int CONFIG_RPC = 9042410;
	// Vanilla gate slot; config.cpp adds it to the supported storages.
	static const string SLOT = "Att_CodeLock";
	static const string ROOT_DIRECTORY = "$profile:Dream";
	static const string DIRECTORY = "$profile:Dream/DigitalCodeLock";
	static const string LOCKS_DIRECTORY = "$profile:Dream/DigitalCodeLock/Locks";
	static const string SETTINGS_PATH = "$profile:Dream/DigitalCodeLock/Settings.json";
	static ref DreamCodeLockConfig Config = new DreamCodeLockConfig();
	static bool Loaded;
	static bool Ready = true;

	static void Load()
	{
		if (Loaded || !GetGame().IsServer())
			return;
		Loaded = true;
		// MakeDirectory creates one level at a time.
		if (!FileExist(ROOT_DIRECTORY))
			MakeDirectory(ROOT_DIRECTORY);
		if (!FileExist(DIRECTORY))
			MakeDirectory(DIRECTORY);
		if (!FileExist(LOCKS_DIRECTORY))
			MakeDirectory(LOCKS_DIRECTORY);
		string path = SETTINGS_PATH;
		string error;
		if (FileExist(path))
		{
			if (!JsonFileLoader<DreamCodeLockConfig>.LoadFile(path, Config, error) || !Config || Config.Version != 1)
			{
				Ready = false;
				DreamCodeLockLog.Error("Cannot read settings; managed lock actions disabled. " + error);
				return;
			}
		}
		else if (!JsonFileLoader<DreamCodeLockConfig>.SaveFile(path, Config, error))
		{
			Ready = false;
			DreamCodeLockLog.Error("Cannot create settings. " + error);
		}
		Config.Validate();
	}

	static bool IsStorage(EntityAI host)
	{
		Load();
		if (!host || !Config || !Config.StorageTypes)
			return false;
		foreach (string type : Config.StorageTypes)
		{
			if (host.IsKindOf(type))
				return true;
		}
		return false;
	}

	static bool CanAttach(EntityAI host)
	{
		if (!IsStorage(host) || host.GetHierarchyParent() || host.IsRuined() || Find(host))
			return false;
		if (host.FindAttachmentBySlotName("Att_ExpansionCodeLock") || host.FindAttachmentBySlotName("Att_CombinationLock"))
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
		if (!IsStorage(host) && !Fence.Cast(host) && !DigitalCodeLock.Cast(host))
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
		array<Man> players = new array<Man>();
		GetGame().GetPlayers(players);
		foreach (Man man : players)
		{
			PlayerBase player = PlayerBase.Cast(man);
			if (player && player.GetIdentity() == identity)
				return player;
		}
		return null;
	}

	static bool CanUse(PlayerBase player, DigitalCodeLock lock)
	{
		return Ready && player && player.GetIdentity() && player.IsAlive() && !player.IsUnconscious() && !player.IsRestrained() && !player.IsInVehicle() && lock && lock.DreamManaged() && !lock.IsRuined() && InReach(player, lock.GetHierarchyParent()) && HasLineOfSight(player, lock.GetHierarchyParent());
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

	static void Log(string message, PlayerBase player, DigitalCodeLock lock)
	{
		if (Config.LogAccess && player && player.GetIdentity())
			DreamCodeLockLog.Info(message + " uid=" + player.GetIdentity().GetId() + " position=" + lock.GetHierarchyParent().GetPosition().ToString());
	}

	static void SendConfig(PlayerBase player, PlayerIdentity identity)
	{
		if (!player || !identity)
			return;
		ScriptRPC rpc = new ScriptRPC();
		rpc.Write(Config.StorageTypes);
		rpc.Send(player, CONFIG_RPC, true, identity);
	}
};
