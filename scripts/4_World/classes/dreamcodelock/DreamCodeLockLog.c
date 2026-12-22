// Server journal of lock actions, one file per server start. Codes are never written.
class DreamCodeLockLog
{
	static const string SET_CODE = "установил код";
	static const string OPEN = "открыл";
	static const string CLOSE = "закрыл";
	static const string CHANGE_CODE = "сменил код";
	static const string REMOVE = "снял замок";
	static const string WRONG_CODE = "неверный код";
	static const string LIMIT_REACHED = "превысил лимит";
	protected static string s_Path;

	// Fixes the file name at server start, so it survives midnight.
	static void Start()
	{
		if (s_Path != "" || !GetGame().IsServer())
			return;
		s_Path = DreamCodeLockRules.LOGS_DIRECTORY + "/" + DateText() + "_" + TimeText("-") + ".log";
	}

	// Records an action on a tent or gate lock.
	static void AddForLock(PlayerBase player, string action, EntityAI host)
	{
		if (!host)
			return;
		if (TentBase.Cast(host))
			Add(player, action, "палатка", host);
		else
			Add(player, action, "забор", host);
	}

	// Records an action on a building door lock.
	static void AddForDoor(PlayerBase player, string action, Building host)
	{
		Add(player, action, "дверь", host);
	}

	protected static void Add(PlayerBase player, string action, string kind, EntityAI host)
	{
		if (!GetGame().IsServer() || !player || !player.GetIdentity() || !host)
			return;
		Start();
		FileHandle file = OpenFile(s_Path, FileMode.APPEND);
		if (!file)
		{
			ErrorEx("DreamDigitalCodeLock: action log could not be written to " + s_Path);
			return;
		}
		PlayerIdentity identity = player.GetIdentity();
		vector position = host.GetPosition();
		string line = DateText() + " " + TimeText(":") + " | " + action + " | " + identity.GetPlainId() + " | " + identity.GetPlainName();
		line += " | " + kind + " " + host.GetType() + " | " + Coordinate(position[0]) + " " + Coordinate(position[1]) + " " + Coordinate(position[2]);
		FPrintln(file, line);
		CloseFile(file);
	}

	protected static string DateText()
	{
		int year, month, day;
		GetYearMonthDay(year, month, day);
		return year.ToString() + "-" + month.ToStringLen(2) + "-" + day.ToStringLen(2);
	}

	protected static string TimeText(string separator)
	{
		int hour, minute, second;
		GetHourMinuteSecond(hour, minute, second);
		return hour.ToStringLen(2) + separator + minute.ToStringLen(2) + separator + second.ToStringLen(2);
	}

	// One decimal place, which float.ToString() does not guarantee.
	protected static string Coordinate(float value)
	{
		int tenths = Math.Round(value * 10);
		string sign;
		if (tenths < 0)
		{
			sign = "-";
			tenths = -tenths;
		}
		int whole = tenths / 10;
		int fraction = tenths % 10;
		return sign + whole.ToString() + "." + fraction.ToString();
	}
};
