modded class ActionConstructor
{
	override void RegisterActions(TTypenameArray actions)
	{
		super.RegisterActions(actions);
		actions.Insert(DreamCodeLockOpenAction);
		actions.Insert(DreamCodeLockCloseAction);
		actions.Insert(DreamCodeLockSetCodeAction);
		actions.Insert(DreamCodeLockChangeCodeAction);
		actions.Insert(DreamCodeLockRemoveAction);
		actions.Insert(DreamCodeLockAttachAction);
		actions.Insert(DreamDoorLockAttachAction);
	}
};
