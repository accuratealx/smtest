modded class ActionConstructor
{
	override void RegisterActions(TTypenameArray actions)
	{
		super.RegisterActions(actions);
		actions.Insert(DreamCodeLockUseAction);
		actions.Insert(DreamCodeLockLockAction);
		actions.Insert(DreamCodeLockResetAction);
		actions.Insert(DreamCodeLockClearGuestsAction);
		actions.Insert(DreamCodeLockRemoveAction);
		actions.Insert(DreamCodeLockAttachAction);
	}
};
