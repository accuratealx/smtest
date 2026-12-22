class DreamCodeLockAim
{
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
