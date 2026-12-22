class DreamCodeLockKeypad
{
	static const int CODE_CHANGE_MS = 120000;
	protected static ref map<string, ref Param2<DigitalCodeLock, int>> s_CodeChanges;
	protected static DigitalCodeLock s_AttachingLock;

	static void Show(DigitalCodeLock lock, PlayerBase player)
	{
		if (GetGame().IsMultiplayer())
			GetGame().RPCSingleParam(lock, DreamCodeLockRules.RPC_OPEN_KEYPAD, new Param1<bool>(true), true, player.GetIdentity());
		else
			Open(lock);
	}

	static void Open(DigitalCodeLock lock)
	{
		#ifndef NO_GUI
		if (!lock || GetGame().GetUIManager().GetMenu())
			return;
		DigitalCodeLockUIBase menu = DigitalCodeLockUIBase.Cast(GetGame().GetUIManager().EnterScriptedMenu(MENU_DIGITAL_CODELOCK, null));
		if (menu)
			menu.SetTargetLock(lock.GetCodeLockComponent());
		#endif
	}

	static void OpenNewLock(DigitalCodeLock lock)
	{
		if (lock && lock.DreamManaged() && !lock.HasPIN() && lock.HasEnergy())
			Open(lock);
	}

	static void StartCodeChange(DigitalCodeLock lock, PlayerBase player)
	{
		if (!s_CodeChanges)
			s_CodeChanges = new map<string, ref Param2<DigitalCodeLock, int>>();
		s_CodeChanges.Set(player.GetIdentity().GetPlainId(), new Param2<DigitalCodeLock, int>(lock, GetGame().GetTime() + CODE_CHANGE_MS));
		Show(lock, player);
	}

	static bool TakeCodeChange(DigitalCodeLock lock, PlayerBase player)
	{
		if (!s_CodeChanges || !player || !player.GetIdentity())
			return false;
		string uid = player.GetIdentity().GetPlainId();
		Param2<DigitalCodeLock, int> change;
		if (!s_CodeChanges.Find(uid, change))
			return false;
		s_CodeChanges.Remove(uid);
		return change.param1 == lock && GetGame().GetTime() < change.param2 && lock.DreamIsOwner(player);
	}

	static void ExpectAttach(ItemBase item)
	{
		DigitalCodeLock lock = DigitalCodeLock.Cast(item);
		if (lock && !DigitalCodeLock_Bunker.Cast(lock) && !GetGame().IsDedicatedServer())
			s_AttachingLock = lock;
	}

	static bool TakeAttach(DigitalCodeLock lock)
	{
		if (!s_AttachingLock || s_AttachingLock != lock)
			return false;
		s_AttachingLock = null;
		return true;
	}
};
