/*
	(c) 2026 | ZenLootCyclingDetection | Zenarchist
*/

class CfgPatches
{
	class ZenLootCyclingDetection
	{
		requiredAddons[] =
		{
			"ZenModCore"
		};
	};
};

class CfgMods
{
	class ZenLootCyclingDetection
	{
		author = "Zenarchist";
		type = "mod";
		version = "1.0";
		dependencies[]=
		{
			"Game",
			"World",
			"Mission"
		};
		class defs
		{
			class gameScriptModule
			{
				value = "";
				files[] = 
				{ 
					"ZenLootCyclingDetection/scripts/3_Game"
				};
			};
			class worldScriptModule
			{
				value = "";
				files[] = 
				{ 
					"ZenLootCyclingDetection/scripts/4_World"
				};
			};
			class missionScriptModule
			{
				value = "";
				files[] = 
				{ 
					"ZenLootCyclingDetection/scripts/5_Mission"
				};
			};
		};
	};
};
