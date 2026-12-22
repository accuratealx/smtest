modded class PlayerBase
{
	override void SetActions(out TInputActionMap InputActionMap)
	{
		super.SetActions(InputActionMap);
		AddAction(DreamCodeLockUseAction, InputActionMap);
		AddAction(DreamCodeLockLockAction, InputActionMap);
		AddAction(DreamCodeLockResetAction, InputActionMap);
		AddAction(DreamCodeLockClearGuestsAction, InputActionMap);
		AddAction(DreamCodeLockRemoveAction, InputActionMap);
	}
};
