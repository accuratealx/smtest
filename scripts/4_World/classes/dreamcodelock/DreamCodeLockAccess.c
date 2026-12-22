//! Who may open a lock without the code; one JSON file per lock in the profile.
class DreamCodeLockAccess
{
	string Owner;
	int CodeTag;
	// Member UID -> 1; a map only for the lookup by UID.
	ref map<string, int> Guests = new map<string, int>();

	//! Ties the data to a code, so that a changed code drops remembered access.
	static int Tag(string pin)
	{
		return pin.Length() * 1000000 + pin.ToInt();
	}

	//! File of a lock, or "" while the lock has no persistent ID yet.
	static string PathFor(EntityAI lock)
	{
		int a, b, c, d;
		lock.GetPersistentID(a, b, c, d);
		if (a == 0 && b == 0 && c == 0 && d == 0)
			return "";
		return DreamCodeLockRules.LOCKS_DIRECTORY + "/" + a.ToString() + "_" + b.ToString() + "_" + c.ToString() + "_" + d.ToString() + ".json";
	}

	//! Writes through a temporary file, so a failed write keeps the old file.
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

	//! Reads a lock file; null when it is unreadable or incomplete.
	static DreamCodeLockAccess Load(string path, out string error)
	{
		DreamCodeLockAccess loaded;
		if (!JsonFileLoader<DreamCodeLockAccess>.LoadFile(path, loaded, error) || !loaded || !loaded.Guests)
			return null;
		return loaded;
	}
};
