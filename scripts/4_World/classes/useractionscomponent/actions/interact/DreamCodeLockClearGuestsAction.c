class DreamCodeLockClearGuestsAction : DreamCodeLockResetAction
{
	void DreamCodeLockClearGuestsAction() { m_Text = "#STR_DREAMCL_CLEAR"; }
	override void OnExecuteServer(ActionData action_data)
	{
		DigitalCodeLock lock = DreamCodeLockRules.TargetLock(action_data.m_Target);
		if (lock)
			lock.DreamClearGuests(action_data.m_Player);
	}
};
