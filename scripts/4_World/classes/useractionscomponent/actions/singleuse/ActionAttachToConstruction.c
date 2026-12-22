modded class ActionAttachToConstruction
{
	override protected void OnExecuteImpl(ActionData action_data)
	{
		DreamCodeLockKeypad.ExpectAttach(action_data.m_MainItem);
		super.OnExecuteImpl(action_data);
	}
};
