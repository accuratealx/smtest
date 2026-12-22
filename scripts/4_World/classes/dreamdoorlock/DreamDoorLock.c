class DreamDoorLock
{
	string Type;
	vector Position;
	int Door;
	string Code;
	bool Locked;
	string Owner;
	ref map<string, int> Guests = new map<string, int>();
	float Battery = -1;

	bool HasCode()
	{
		return Code != "";
	}

	string Key()
	{
		return DreamDoorLocks.MakeKey(Type, Position, Door);
	}

	bool Allowed(PlayerBase player)
	{
		if (!player || !player.GetIdentity())
			return false;
		string uid = player.GetIdentity().GetPlainId();
		return uid == Owner || Guests.Contains(uid);
	}
};
