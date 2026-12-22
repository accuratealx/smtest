class DreamCodeLockAccess
{
	string Owner;
	int CodeTag;
	ref map<string, int> Guests = new map<string, int>();

	static int Tag(string pin)
	{
		return pin.Length() * 1000000 + pin.ToInt();
	}

	static string PathFor(EntityAI lock)
	{
		int a, b, c, d;
		lock.GetPersistentID(a, b, c, d);
		if (a == 0 && b == 0 && c == 0 && d == 0)
			return "";
		return DreamCodeLockRules.LOCKS_DIRECTORY + "/" + a.ToString() + "_" + b.ToString() + "_" + c.ToString() + "_" + d.ToString() + ".json";
	}

	bool Save(string path, out string error)
	{
		DreamCodeLockRules.CreateDirectories();
		string temporary = path + ".tmp";
		bool saved = JsonFileLoader<DreamCodeLockAccess>.SaveFile(temporary, this, error);
		if (saved)
			saved = CopyFile(temporary, path);
		if (FileExist(temporary))
			DeleteFile(temporary);
		return saved;
	}

	static DreamCodeLockAccess Load(string path, out string error)
	{
		DreamCodeLockAccess loaded;
		if (!JsonFileLoader<DreamCodeLockAccess>.LoadFile(path, loaded, error) || !loaded || !loaded.Guests)
			return null;
		return loaded;
	}
};
