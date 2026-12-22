// On a tent, lock actions are offered only while the cursor is on an entrance or on the lock.
// Tent parts are proxies that do not exist over the network, so the client also sends the
// proxy bone index (as vanilla does for IsUsingProxies actions) and the server checks it
// while reading the request. The action target itself stays as vanilla reads it.
class DreamCodeLockAim
{
	// Condition for the local cursor; a dedicated server has already checked in Read.
	static bool OnLockPart(ActionTarget target)
	{
		if (GetGame().IsDedicatedServer())
			return true;
		TentBase tent = TargetTent(target);
		return !tent || (target.GetParent() == tent && tent.DreamIsEntrancePart(target.GetObject(), target.GetComponentIndex()));
	}

	static void Write(ParamsWriteContext ctx, ActionTarget target)
	{
		ctx.Write(PartBone(target));
	}

	static bool Read(ParamsReadContext ctx, ActionTarget target)
	{
		int bone;
		if (!ctx.Read(bone))
			return false;
		TentBase tent = TargetTent(target);
		if (!tent)
			return true;
		if (bone < 0 || target.GetParent() != tent)
			return false;
		return tent.DreamIsEntrancePart(tent.GetBoneObject(bone), target.GetComponentIndex());
	}

	// Null for doors, fences and the lock itself: those are not restricted.
	protected static TentBase TargetTent(ActionTarget target)
	{
		EntityAI host = DreamCodeLockRules.TargetHost(target);
		if (!DreamCodeLockRules.IsLockableTent(host))
			return null;
		return TentBase.Cast(host);
	}

	protected static int PartBone(ActionTarget target)
	{
		if (!target || !target.GetObject())
			return -1;
		Entity parent = Entity.Cast(target.GetParent());
		if (!parent)
			return -1;
		array<string> names = new array<string>();
		target.GetObject().GetActionComponentNameList(target.GetComponentIndex(), names);
		foreach (string name : names)
		{
			int bone = parent.GetBoneIndex(name);
			if (bone >= 0)
				return bone;
		}
		return -1;
	}
};
