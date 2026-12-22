// A door has no lock item to play item sounds on, so clients play the sound at the door.
class DreamDoorSound
{
	static const string LOCK_SOUND_SET = "digitalLock_mechanism_Lock_SoundSet";
	static const float RANGE = 50.0;

	// Server side: makes every player near the door hear the lock close.
	static void PlayLock(DreamDoorTarget door)
	{
		vector position = door.Host.GetDoorSoundPos(door.Door);
		if (position == vector.Zero)
			position = door.Host.GetPosition();
		if (!GetGame().IsMultiplayer())
		{
			Play(position);
			return;
		}
		array<Man> players = new array<Man>();
		GetGame().GetPlayers(players);
		foreach (Man man : players)
		{
			PlayerBase player = PlayerBase.Cast(man);
			if (player && player.GetIdentity() && vector.Distance(player.GetPosition(), position) <= RANGE)
				player.RPCSingleParam(DreamCodeLockRules.RPC_DOOR_LOCK_SOUND, new Param1<vector>(position), true, player.GetIdentity());
		}
	}

	static void OnPlayLock(ParamsReadContext ctx)
	{
		Param1<vector> position = new Param1<vector>(vector.Zero);
		if (ctx.Read(position))
			Play(position.param1);
	}

	protected static void Play(vector position)
	{
		EffectSound sound = SEffectManager.PlaySound(LOCK_SOUND_SET, position);
		if (sound)
			sound.SetAutodestroy(true);
	}
};
