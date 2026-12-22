class DreamDoorTarget
{
	Building Host;
	int Door;
	string Id;

	void DreamDoorTarget(Building host, int door)
	{
		Host = host;
		Door = door;
		Id = DreamDoorLocks.KeyOf(host, door);
	}

	static DreamDoorTarget From(ActionTarget target)
	{
		if (!target)
			return null;
		Building host = Building.Cast(target.GetObject());
		if (!host)
			return null;
		int door = host.GetDoorIndex(target.GetComponentIndex());
		if (door < 0)
			return null;
		return new DreamDoorTarget(host, door);
	}

	bool Registered()
	{
		return DreamDoorLocks.Has(Id);
	}

	bool HasCode()
	{
		return DreamDoorLocks.HasCode(Id);
	}

	bool IsOwner(PlayerBase player)
	{
		return DreamDoorLocks.IsOwner(player, Id);
	}

	bool IsLocked()
	{
		return Host.IsDoorLocked(Door);
	}

	bool IsOpen()
	{
		return Host.IsDoorOpen(Door);
	}

	bool InReach(PlayerBase player)
	{
		if (!player)
			return false;
		vector position = Host.GetDoorSoundPos(Door);
		if (position == vector.Zero)
			return vector.Distance(player.GetPosition(), Host.GetPosition()) <= 50.0;
		return vector.Distance(player.GetPosition(), position) <= 4.0;
	}
};
