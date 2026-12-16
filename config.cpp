////////////////////////////////////////////////////////////////////
//DeRap: config.bin
//Produced from mikero's Dos Tools Dll version 9.45
//https://mikero.bytex.digital/Downloads
//'now' is Sun Nov 29 02:30:15 2026 : 'file' last modified on Thu Jan 01 03:00:00 1970
////////////////////////////////////////////////////////////////////

#define _ARMA_

class CfgPatches
{
	class MF_CodeLock
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] = {"DZ_Scripts","DZ_Gear_Camping","DZ_Gear_Containers","DZ_Gear_Nasdara"};
	};
};
class CfgMods
{
	class MeFriendosCodeLock
	{
		dir = "MeFriendosCodeLock";
		name = "Digital Lock Extensions";
		author = "PapaGordon";
		version = "1.1.0";
		type = "mod";
		dependencies[] = {"World","Mission"};
		class defs
		{
			class worldScriptModule
			{
				value = "";
				files[] = {"MeFriendosCodeLock/scripts/4_World"};
			};
			class missionScriptModule
			{
				value = "";
				files[] = {"MeFriendosCodeLock/scripts/5_Mission"};
			};
		};
	};
};
class CfgSlots
{
	class Slot_MF_Att_CodeLock
	{
		name = "MF_Att_CodeLock";
		displayName = "$STR_MFCL_SLOT";
		ghostIcon = "set:dayz_inventory image:cat_common_cargo";
	};
};
class CfgVehicles
{
	class Inventory_Base;
	class Container_Base;
	class TentBase;
	class DigitalCodeLock: Inventory_Base
	{
		inventorySlot[] += {"MF_Att_CodeLock"};
	};
	class MediumTent: TentBase
	{
		attachments[] += {"MF_Att_CodeLock"};
	};
	class LargeTent: TentBase
	{
		attachments[] += {"MF_Att_CodeLock"};
	};
	class CarTent: TentBase
	{
		attachments[] += {"MF_Att_CodeLock"};
	};
	class PartyTent: TentBase
	{
		attachments[] += {"MF_Att_CodeLock"};
	};
	class WoodenCrate: Container_Base
	{
		attachments[] += {"MF_Att_CodeLock"};
	};
	class SeaChest: Container_Base
	{
		attachments[] += {"MF_Att_CodeLock"};
	};
	class Barrel_ColorBase: Container_Base
	{
		attachments[] += {"MF_Att_CodeLock"};
	};
};
