modded class PlayerBase
{
	override void SetActions(out TInputActionMap InputActionMap)
	{
		super.SetActions(InputActionMap);
		AddAction(DreamCodeLockOpenAction, InputActionMap);
		AddAction(DreamCodeLockCloseAction, InputActionMap);
		AddAction(DreamCodeLockSetCodeAction, InputActionMap);
		AddAction(DreamCodeLockChangeCodeAction, InputActionMap);
		AddAction(DreamCodeLockRemoveAction, InputActionMap);
	}
};
