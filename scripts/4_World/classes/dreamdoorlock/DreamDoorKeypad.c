class DreamDoorKeypad
{
	static const int SET_CODE = 0;
	static const int OPEN = 1;
	static const int CHANGE_CODE = 2;
	static const int SESSION_MS = 120000;
	// The client menu only needs to know that a code exists, not the code itself.
	protected static const string PLACEHOLDER_CODE = "0000";
	protected static ref map<string, ref Param3<string, int, int>> s_Sessions = new map<string, ref Param3<string, int, int>>();
	protected static ref CodeLockComponent s_Target;

	static void Start(PlayerBase player, DreamDoorTarget door, int mode)
	{
		string uid = player.GetIdentity().GetPlainId();
		s_Sessions.Set(uid, new Param3<string, int, int>(door.Id, mode, GetGame().GetTime() + SESSION_MS));
		bool hasCode = mode != SET_CODE;
		if (GetGame().IsMultiplayer())
			player.RPCSingleParam(DreamCodeLockRules.RPC_OPEN_DOOR_KEYPAD, new Param1<bool>(hasCode), true, player.GetIdentity());
		else
			Open(player, hasCode);
	}

	static void OnOpen(PlayerBase player, ParamsReadContext ctx)
	{
		Param1<bool> hasCode = new Param1<bool>(false);
		if (ctx.Read(hasCode))
			Open(player, hasCode.param1);
	}

	static void Open(PlayerBase player, bool hasCode)
	{
		#ifndef NO_GUI
		if (GetGame().GetUIManager().GetMenu())
			return;
		if (!s_Target || s_Target.GetParent() != player)
			s_Target = new CodeLockComponent(player);
		if (hasCode)
			s_Target.SetLockCode(PLACEHOLDER_CODE, false);
		else
			s_Target.ResetPIN(false);
		DreamCodeLockKeypad.EnterMenu(s_Target);
		#endif
	}

	static void OnResponse(ParamsReadContext ctx)
	{
		Param1<bool> response = new Param1<bool>(false);
		if (!ctx.Read(response))
			return;
		#ifndef NO_GUI
		DigitalCodeLockUIBase menu = DigitalCodeLockUIBase.Cast(GetGame().GetUIManager().FindMenu(MENU_DIGITAL_CODELOCK));
		if (menu)
			menu.CodeResponse(response.param1);
		#endif
	}

	static bool CheckCode(PlayerBase player, string pin)
	{
		if (!player || !player.GetIdentity())
			return false;
		string uid = player.GetIdentity().GetPlainId();
		Param3<string, int, int> session;
		if (!s_Sessions.Find(uid, session))
			return false;
		if (GetGame().GetTime() > session.param3)
		{
			s_Sessions.Remove(uid);
			return false;
		}
		bool success = Apply(player, session.param1, session.param2, pin);
		if (success || session.param2 != SET_CODE)
			s_Sessions.Remove(uid);
		return success;
	}

	protected static bool Apply(PlayerBase player, string key, int mode, string pin)
	{
		DreamDoorLock record = DreamDoorLocks.Get(key);
		if (!record || !DreamCodeLockRules.ValidCode(pin) || !player.IsAlive() || player.IsUnconscious() || player.IsRestrained())
			return false;
		Building host = DreamDoorLocks.FindBuilding(record);
		if (!host)
			return false;
		DreamDoorTarget door = new DreamDoorTarget(host, record.Door);
		if (!door.InReach(player))
			return false;
		string uid = player.GetIdentity().GetPlainId();
		if (mode == OPEN)
		{
			if (pin != record.Code)
			{
				DreamCodeLockLog.AddForDoor(player, DreamCodeLockLog.WRONG_CODE, host, pin);
				return false;
			}
			if (uid != record.Owner)
				record.Guests.Set(uid, 1);
			DreamDoorHost.Open(door, record);
			DreamCodeLockLog.AddForDoor(player, DreamCodeLockLog.OPEN, host);
			return true;
		}
		if (uid != record.Owner || (mode == SET_CODE) == record.HasCode())
			return false;
		record.Code = pin;
		record.Guests.Clear();
		if (mode == SET_CODE)
			DreamDoorHost.Close(door, record);
		DreamDoorLocks.Set(record);
		if (mode == SET_CODE)
		{
			DreamDoorSound.PlayLock(door);
			DreamCodeLockLog.AddForDoor(player, DreamCodeLockLog.SET_CODE, host, pin);
		}
		else
			DreamCodeLockLog.AddForDoor(player, DreamCodeLockLog.CHANGE_CODE, host, pin);
		return true;
	}
};
