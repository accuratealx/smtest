class DreamDoorLocks
{
	protected static const float BUILDING_SEARCH_RADIUS = 1.0;
	protected static const int DOORS_PER_RPC = 50;
	protected static ref map<string, ref DreamDoorLock> s_Doors = new map<string, ref DreamDoorLock>();
	protected static ref map<string, ref Param2<int, bool>> s_ClientDoors = new map<string, ref Param2<int, bool>>();

	static string KeyOf(Building host, int door)
	{
		return MakeKey(host.GetType(), host.GetPosition(), door);
	}

	static string MakeKey(string type, vector position, int door)
	{
		return BuildingName(type, position) + "_" + door.ToString();
	}

	static string BuildingName(string type, vector position)
	{
		int x = Math.Round(position[0] * 10);
		int y = Math.Round(position[1] * 10);
		int z = Math.Round(position[2] * 10);
		return type + "_" + x.ToString() + "_" + y.ToString() + "_" + z.ToString();
	}

	static DreamDoorLock Get(string key)
	{
		DreamDoorLock door;
		s_Doors.Find(key, door);
		return door;
	}

	static bool Has(string key)
	{
		if (GetGame().IsServer())
			return s_Doors.Contains(key);
		return s_ClientDoors.Contains(key);
	}

	static bool HasCode(string key)
	{
		if (GetGame().IsServer())
		{
			DreamDoorLock door = Get(key);
			return door && door.HasCode();
		}
		Param2<int, bool> info;
		return s_ClientDoors.Find(key, info) && info.param2;
	}

	static bool IsOwner(PlayerBase player, string key)
	{
		if (!player || !player.GetIdentity())
			return false;
		string uid = player.GetIdentity().GetPlainId();
		if (GetGame().IsServer())
		{
			DreamDoorLock door = Get(key);
			return door && door.Owner == uid;
		}
		Param2<int, bool> info;
		return s_ClientDoors.Find(key, info) && info.param1 == uid.Hash();
	}

	static int CountOwned(string uid)
	{
		int count;
		foreach (DreamDoorLock door : s_Doors)
		{
			if (door.Owner == uid)
				count++;
		}
		return count;
	}

	static Building FindBuilding(DreamDoorLock door)
	{
		array<Object> objects = new array<Object>();
		GetGame().GetObjectsAtPosition3D(door.Position, BUILDING_SEARCH_RADIUS, objects, null);
		foreach (Object candidate : objects)
		{
			Building host = Building.Cast(candidate);
			if (host && KeyOf(host, door.Door) == door.Key())
				return host;
		}
		return null;
	}

	static void Load()
	{
		DreamCodeLockRules.CreateDirectories();
		string fileName;
		FileAttr attributes;
		FindFileHandle handle = FindFile(DreamCodeLockRules.DOORS_DIRECTORY + "/*" + DreamCodeLockRules.JSON_EXTENSION, fileName, attributes, 0);
		if (!handle)
			return;
		bool found = true;
		while (found)
		{
			LoadBuilding(DreamCodeLockRules.DOORS_DIRECTORY + "/" + fileName);
			found = FindNextFile(handle, fileName, attributes);
		}
		CloseFindFile(handle);
		ApplyLocks();
	}

	protected static void LoadBuilding(string path)
	{
		DreamDoorLockList list;
		string error;
		if (!JsonFileLoader<DreamDoorLockList>.LoadFile(path, list, error) || !list || !list.Doors)
		{
			ErrorEx(DreamCodeLockRules.LOG_PREFIX + "door locks could not be loaded from " + path + ". " + error);
			return;
		}
		foreach (DreamDoorLock door : list.Doors)
		{
			if (door && door.Guests)
				s_Doors.Set(door.Key(), door);
		}
	}

	protected static void ApplyLocks()
	{
		foreach (string key, DreamDoorLock door : s_Doors)
		{
			Building host = FindBuilding(door);
			if (!host)
				ErrorEx(DreamCodeLockRules.LOG_PREFIX + "building of a locked door not found: " + key);
			else if (door.Locked && door.HasCode())
				host.LockDoor(door.Door, true);
		}
	}

	static bool Save(DreamDoorLock record)
	{
		DreamCodeLockRules.CreateDirectories();
		string building = BuildingName(record.Type, record.Position);
		string path = DreamCodeLockRules.DOORS_DIRECTORY + "/" + building + DreamCodeLockRules.JSON_EXTENSION;
		DreamDoorLockList list = new DreamDoorLockList();
		foreach (DreamDoorLock door : s_Doors)
		{
			if (BuildingName(door.Type, door.Position) == building)
				list.Doors.Insert(door);
		}
		if (list.Doors.Count() == 0)
			return !FileExist(path) || DeleteFile(path);
		string temporary = path + DreamCodeLockRules.TEMPORARY_EXTENSION;
		string error;
		bool saved = JsonFileLoader<DreamDoorLockList>.SaveFile(temporary, list, error);
		saved = DreamCodeLockRules.CommitFile(temporary, path, saved);
		if (!saved)
			ErrorEx(DreamCodeLockRules.LOG_PREFIX + "door locks could not be saved to " + path + ". " + error);
		return saved;
	}

	static void Set(DreamDoorLock door)
	{
		s_Doors.Set(door.Key(), door);
		Save(door);
		Broadcast(door.Key(), door);
	}

	static void Remove(string key)
	{
		DreamDoorLock door = Get(key);
		if (!door)
			return;
		s_Doors.Remove(key);
		Save(door);
		Broadcast(key, null);
	}

	// RPC_DOOR_INFO: int count, then count times: string key, bool locked, int ownerHash, bool hasCode.
	protected static void Broadcast(string key, DreamDoorLock door)
	{
		ScriptRPC rpc = new ScriptRPC();
		int count = 1;
		rpc.Write(count);
		WriteInfo(rpc, key, door);
		array<Man> players = new array<Man>();
		GetGame().GetPlayers(players);
		foreach (Man man : players)
			SendInfo(PlayerBase.Cast(man), rpc);
	}

	static void SendAll(PlayerBase player)
	{
		int total = s_Doors.Count();
		for (int start = 0; start < total; start += DOORS_PER_RPC)
		{
			int count = total - start;
			if (count > DOORS_PER_RPC)
				count = DOORS_PER_RPC;
			ScriptRPC rpc = new ScriptRPC();
			rpc.Write(count);
			for (int i = start; i < start + count; i++)
				WriteInfo(rpc, s_Doors.GetKey(i), s_Doors.GetElement(i));
			SendInfo(player, rpc);
		}
	}

	protected static void WriteInfo(ScriptRPC rpc, string key, DreamDoorLock door)
	{
		bool locked = door != null;
		int ownerHash;
		bool hasCode;
		if (door)
		{
			ownerHash = door.Owner.Hash();
			hasCode = door.HasCode();
		}
		rpc.Write(key);
		rpc.Write(locked);
		rpc.Write(ownerHash);
		rpc.Write(hasCode);
	}

	protected static void SendInfo(PlayerBase player, ScriptRPC rpc)
	{
		if (!player || !player.GetIdentity())
			return;
		rpc.Send(player, DreamCodeLockRules.RPC_DOOR_INFO, true, player.GetIdentity());
	}

	static void ResetClient()
	{
		s_ClientDoors.Clear();
	}

	static void OnInfo(ParamsReadContext ctx)
	{
		int count;
		if (!ctx.Read(count))
			return;
		for (int i = 0; i < count; i++)
		{
			string key;
			bool locked;
			int ownerHash;
			bool hasCode;
			if (!ctx.Read(key) || !ctx.Read(locked) || !ctx.Read(ownerHash) || !ctx.Read(hasCode))
				return;
			if (locked)
				s_ClientDoors.Set(key, new Param2<int, bool>(ownerHash, hasCode));
			else
				s_ClientDoors.Remove(key);
		}
	}
};
