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

	override void OnRPC(PlayerIdentity sender, int rpc_type, ParamsReadContext ctx)
	{
		if (GetGame().IsServer())
		{
			if (DreamOnServerRPC(sender, rpc_type, ctx))
				return;
		}
		else if (DreamOnClientRPC(rpc_type, ctx))
			return;
		super.OnRPC(sender, rpc_type, ctx);
	}

	protected bool DreamOnServerRPC(PlayerIdentity sender, int rpc_type, ParamsReadContext ctx)
	{
		if (rpc_type == ERPCs.RPC_CODE_LOCK_UI_ACTION)
			return true;
		if (rpc_type != ERPCs.RPC_CODE_LOCK_REQUEST)
			return false;
		Param1<string> code = new Param1<string>("");
		if (DreamCodeLockRules.Player(sender) != this || !ctx.Read(code))
			return true;
		bool success = DreamDoorKeypad.CheckCode(this, code.param1);
		RPCSingleParam(ERPCs.RPC_CODE_LOCK_RESPONSE, new Param1<bool>(success), true, sender);
		return true;
	}

	protected bool DreamOnClientRPC(int rpc_type, ParamsReadContext ctx)
	{
		if (rpc_type == DreamCodeLockRules.RPC_ADMIN)
		{
			Param1<bool> admin = new Param1<bool>(false);
			if (ctx.Read(admin))
				DreamCodeLockRules.ClientAdmin = admin.param1;
			DreamDoorLocks.ResetClient();
			return true;
		}
		if (rpc_type == DreamCodeLockRules.RPC_DOOR_INFO)
			DreamDoorLocks.OnInfo(ctx);
		else if (rpc_type == DreamCodeLockRules.RPC_OPEN_DOOR_KEYPAD)
			DreamDoorKeypad.OnOpen(this, ctx);
		else if (rpc_type == DreamCodeLockRules.RPC_DOOR_LOCK_SOUND)
			DreamDoorSound.OnPlayLock(ctx);
		else if (rpc_type == ERPCs.RPC_CODE_LOCK_RESPONSE)
			DreamDoorKeypad.OnResponse(ctx);
		else
			return false;
		return true;
	}
};
