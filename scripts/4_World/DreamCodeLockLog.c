// Writes the mod's log to one file per day in $profile:Dream/DigitalCodeLock/Logs.
class DreamCodeLockLog
{
	static const string DIRECTORY = "$profile:Dream/DigitalCodeLock/Logs";
	static const string PREFIX = "[Dream Code Lock] ";
	protected static bool s_DirectoryReady;

	//! Records an event in the daily log file.
	static void Info(string message)
	{
		Write("INFO", message);
	}

	//! Records a problem in the daily log file and in the server RPT.
	static void Error(string message)
	{
		Print(PREFIX + message);
		Write("ERROR", message);
	}

	protected static void Write(string level, string message)
	{
		if (!GetGame().IsServer())
			return;
		if (!s_DirectoryReady)
		{
			// MakeDirectory creates one level at a time.
			if (!FileExist(DreamCodeLockRules.ROOT_DIRECTORY))
				MakeDirectory(DreamCodeLockRules.ROOT_DIRECTORY);
			if (!FileExist(DreamCodeLockRules.DIRECTORY))
				MakeDirectory(DreamCodeLockRules.DIRECTORY);
			if (!FileExist(DIRECTORY))
				MakeDirectory(DIRECTORY);
			s_DirectoryReady = FileExist(DIRECTORY);
		}

		int year, month, day, hour, minute, second;
		GetYearMonthDay(year, month, day);
		GetHourMinuteSecond(hour, minute, second);
		string date = year.ToString() + "-" + month.ToStringLen(2) + "-" + day.ToStringLen(2);
		string time = hour.ToStringLen(2) + ":" + minute.ToStringLen(2) + ":" + second.ToStringLen(2);

		FileHandle file = OpenFile(DIRECTORY + "/" + date + ".log", FileMode.APPEND);
		if (!file)
		{
			Print(PREFIX + "Cannot open log file in " + DIRECTORY);
			return;
		}
		FPrintln(file, date + " " + time + " " + level + " " + message);
		CloseFile(file);
	}
};
