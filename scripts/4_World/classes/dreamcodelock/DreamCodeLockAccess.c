class DreamCodeLockAccess
{
	// Puts the code length above any code of DreamCodeLockRules.MAX_CODE_LENGTH digits.
	protected static const int TAG_LENGTH_FACTOR = 1000000;

	string Owner;
	int CodeTag;
	ref map<string, int> Guests = new map<string, int>();
	// Owner or guests differ from the file; a changed PIN is found by CodeTag instead.
	[NonSerialized()]
	protected bool m_Unsaved;

	static int Tag(string pin)
	{
		return pin.Length() * TAG_LENGTH_FACTOR + pin.ToInt();
	}

	static string PathFor(EntityAI lock)
	{
		int a, b, c, d;
		lock.GetPersistentID(a, b, c, d);
		if (a == 0 && b == 0 && c == 0 && d == 0)
			return "";
		return DreamCodeLockRules.LOCKS_DIRECTORY + "/" + a.ToString() + "_" + b.ToString() + "_" + c.ToString() + "_" + d.ToString() + DreamCodeLockRules.JSON_EXTENSION;
	}

	// The first player to be remembered becomes the owner, later ones are guests.
	void Remember(string uid)
	{
		if (Owner == "")
		{
			Owner = uid;
			m_Unsaved = true;
		}
		else if (Owner != uid && !Guests.Contains(uid))
		{
			Guests.Set(uid, 1);
			m_Unsaved = true;
		}
	}

	void ClearGuests()
	{
		Guests.Clear();
		m_Unsaved = true;
	}

	void MarkUnsaved()
	{
		m_Unsaved = true;
	}

	// Writes the file only if it would differ from the last one written or read.
	bool SaveChanges(string path, int codeTag, out string error)
	{
		if (!m_Unsaved && CodeTag == codeTag)
			return true;
		CodeTag = codeTag;
		if (!Save(path, error))
			return false;
		m_Unsaved = false;
		return true;
	}

	protected bool Save(string path, out string error)
	{
		DreamCodeLockRules.CreateDirectories();
		string temporary = path + DreamCodeLockRules.TEMPORARY_EXTENSION;
		bool saved = JsonFileLoader<DreamCodeLockAccess>.SaveFile(temporary, this, error);
		return DreamCodeLockRules.CommitFile(temporary, path, saved);
	}

	static DreamCodeLockAccess Load(string path, out string error)
	{
		DreamCodeLockAccess loaded;
		if (!JsonFileLoader<DreamCodeLockAccess>.LoadFile(path, loaded, error) || !loaded || !loaded.Guests)
			return null;
		return loaded;
	}
};
