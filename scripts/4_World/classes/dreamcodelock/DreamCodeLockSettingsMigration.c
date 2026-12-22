// Shape of Settings.json before the limit was renamed; only read, so the old key is never saved.
class DreamCodeLockLegacySettings
{
	int MaxDoorsPerPlayer;
};

// Upgrades a Settings.json that has no MaxLocksPerPlayer key.
class DreamCodeLockSettingsMigration
{
	// Looks at the text because the loader does not keep the field initializer for a missing key.
	static bool Required(string path)
	{
		FileHandle file = OpenFile(path, FileMode.READ);
		if (file == 0)
			return false;
		bool found;
		string line;
		while (!found && FGets(file, line) >= 0)
			found = line.Contains("\"MaxLocksPerPlayer\"");
		CloseFile(file);
		return !found;
	}

	// Sets the limit from the old key or the default and saves the file in the current shape.
	static void Apply(string path, DreamCodeLockSettings settings)
	{
		DreamCodeLockSettings defaults = new DreamCodeLockSettings();
		settings.MaxLocksPerPlayer = defaults.MaxLocksPerPlayer;
		string error;
		DreamCodeLockLegacySettings legacy;
		if (!JsonFileLoader<DreamCodeLockLegacySettings>.LoadFile(path, legacy, error) || !legacy)
		{
			ErrorEx("DreamDigitalCodeLock: old settings could not be read, default limit used. " + error);
			return;
		}
		if (legacy.MaxDoorsPerPlayer > 0)
			settings.MaxLocksPerPlayer = legacy.MaxDoorsPerPlayer;
		if (!JsonFileLoader<DreamCodeLockSettings>.SaveFile(path, settings, error))
			ErrorEx("DreamDigitalCodeLock: settings could not be saved. " + error);
	}
};
