class DreamCodeLockAccess
{
	string Owner;
	int CodeTag;
	ref array<string> Guests = new array<string>();
};

class DreamCodeLockRules
{
	// Vanilla gate slot; config.cpp adds it to the tents below.
	static const string SLOT = "Att_CodeLock";
	static ref array<string> STORAGE_TYPES = {"MediumTent", "LargeTent", "CarTent", "PartyTent"};
	// Guests remembered per lock; later ones have to enter the code each time.
	static const int MAX_GUESTS = 100;
	// Minimum pause between code attempts of one player, on top of vanilla brute-force protection.
	static const int ATTEMPT_INTERVAL_MS = 1500;
	static const string ROOT_DIRECTORY = "$profile:Dream";
	static const string DIRECTORY = "$profile:Dream/DigitalCodeLock";
	static const string LOCKS_DIRECTORY = "$profile:Dream/DigitalCodeLock/Locks";
	protected static bool s_DirectoriesReady;

	//! Creates the profile folders for lock data and logs on the server.
	static bool CreateDirectories()
	{
		if (s_DirectoriesReady || !GetGame().IsServer())
			return s_DirectoriesReady;
		// MakeDirectory creates one level at a time.
		array<string> directories = {ROOT_DIRECTORY, DIRECTORY, LOCKS_DIRECTORY, DreamCodeLockLog.DIRECTORY};
		foreach (string directory : directories)
		{
			if (!FileExist(directory))
				MakeDirectory(directory);
		}
		s_DirectoriesReady = FileExist(LOCKS_DIRECTORY) && FileExist(DreamCodeLockLog.DIRECTORY);
		return s_DirectoriesReady;
	}

	static bool IsStorage(EntityAI host)
	{
		if (!host)
			return false;
		foreach (string type : STORAGE_TYPES)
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

	static void Log(string message, PlayerBase player, DigitalCodeLock lock)
	{
		if (player && player.GetIdentity())
			DreamCodeLockLog.Info(message + " uid=" + player.GetIdentity().GetId() + " position=" + lock.GetHierarchyParent().GetPosition().ToString());
	}
};
