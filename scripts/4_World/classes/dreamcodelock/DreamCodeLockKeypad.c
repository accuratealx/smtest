//! Who gets the vanilla keypad menu and what the next confirmed code means.
class DreamCodeLockKeypad
{
	// How long an owner's "change code" waits for the new code.
	static const int CODE_CHANGE_MS = 120000;
	// Owner UID -> lock and deadline of a pending code change (server).
	protected static ref map<string, ref Param2<DigitalCodeLock, int>> s_CodeChanges;
	// Lock this client is attaching; its keypad opens once it sits in the slot.
	protected static DigitalCodeLock s_AttachingLock;
	// Player UID and kind of request -> time before which the next one is ignored (server).
	protected static ref map<string, int> s_NextRequest;

	//! Opens the keypad for this player: over RPC on a server, directly offline.
	static void Show(DigitalCodeLock lock, PlayerBase player)
	{
		if (GetGame().IsMultiplayer())
			GetGame().RPCSingleParam(lock, DreamCodeLockRules.RPC_OPEN_KEYPAD, new Param1<bool>(true), true, player.GetIdentity());
		else
			Open(lock);
	}

	//! Opens the keypad menu on this machine.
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

	//! The next code this owner confirms on the lock becomes its new code.
	static void StartCodeChange(DigitalCodeLock lock, PlayerBase player)
	{
		if (!s_CodeChanges)
			s_CodeChanges = new map<string, ref Param2<DigitalCodeLock, int>>();
		s_CodeChanges.Set(player.GetIdentity().GetId(), new Param2<DigitalCodeLock, int>(lock, GetGame().GetTime() + CODE_CHANGE_MS));
		Show(lock, player);
	}

	//! True once if this owner started a code change on this lock and it has not expired.
	static bool TakeCodeChange(DigitalCodeLock lock, PlayerBase player)
	{
		if (!s_CodeChanges || !player || !player.GetIdentity())
			return false;
		string uid = player.GetIdentity().GetId();
		Param2<DigitalCodeLock, int> change;
		if (!s_CodeChanges.Find(uid, change))
			return false;
		s_CodeChanges.Remove(uid);
		return change.param1 == lock && GetGame().GetTime() < change.param2 && lock.DreamOwner(player);
	}

	//! Server gate for keypad RPCs: a player in reach of a powered lock, at most one per interval.
	static bool AcceptRequest(DigitalCodeLock lock, PlayerIdentity identity, int interval)
	{
		PlayerBase player = DreamCodeLockRules.Player(identity);
		if (!DreamCodeLockRules.CanUse(player, lock) || !lock.HasEnergy())
			return false;
		if (!s_NextRequest || s_NextRequest.Count() > 1000)
			s_NextRequest = new map<string, int>();
		string key = identity.GetId() + ":" + interval.ToString();
		int next;
		int now = GetGame().GetTime();
		if (s_NextRequest.Find(key, next) && now < next)
			return false;
		s_NextRequest.Set(key, now + interval);
		return true;
	}

	//! Called by attach actions on the attaching client, before the lock moves.
	static void ExpectAttach(ItemBase item)
	{
		DigitalCodeLock lock = DigitalCodeLock.Cast(item);
		if (lock && !DigitalCodeLock_Bunker.Cast(lock) && !GetGame().IsDedicatedServer())
			s_AttachingLock = lock;
	}

	//! True once for the lock this client has just attached.
	static bool TakeAttach(DigitalCodeLock lock)
	{
		if (!s_AttachingLock || s_AttachingLock != lock)
			return false;
		s_AttachingLock = null;
		return true;
	}
};
