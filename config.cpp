#define _ARMA_

class CfgPatches
{
	class DreamDigitalCodeLock
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] = {"DZ_Scripts","DZ_Gear_Camping","DZ_Gear_Containers","DZ_Gear_Nasdara"};
	};
};
class CfgMods
{
	class DreamDigitalCodeLock
	{
		dir = "DreamDigitalCodeLock";
		name = "DreamDigitalCodeLock";
		author = "PapaGordon";
		version = "1.1.0";
		type = "mod";
		dependencies[] = {"World","Mission"};
		class defs
		{
			class worldScriptModule
			{
				value = "";
				files[] = {"DreamDigitalCodeLock/scripts/4_World"};
			};
			class missionScriptModule
			{
				value = "";
				files[] = {"DreamDigitalCodeLock/scripts/5_Mission"};
			};
		};
	};
};
class CfgVehicles
{
	class Container_Base;
	class TentBase;
	class MediumTent: TentBase
	{
		attachments[] += {"Att_CodeLock"};
	};
	class LargeTent: TentBase
	{
		attachments[] += {"Att_CodeLock"};
	};
	class CarTent: TentBase
	{
		attachments[] += {"Att_CodeLock"};
	};
	class PartyTent: TentBase
	{
		attachments[] += {"Att_CodeLock"};
	};
	class WoodenCrate: Container_Base
	{
		attachments[] += {"Att_CodeLock"};
	};
	class SeaChest: Container_Base
	{
		attachments[] += {"Att_CodeLock"};
	};
	class Barrel_ColorBase: Container_Base
	{
		attachments[] += {"Att_CodeLock"};
	};
};
