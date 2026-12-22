modded class ActionAttachToConstruction
{
	// Vanilla attaches the code lock to a gate with this action; open the keypad right after.
	override protected void OnExecuteImpl(ActionData action_data)
	{
		DreamCodeLockKeypad.ExpectAttach(action_data.m_MainItem);
		super.OnExecuteImpl(action_data);
	}
};
