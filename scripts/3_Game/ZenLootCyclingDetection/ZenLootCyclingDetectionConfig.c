ref ZenLootCyclingDetectionConfig g_ZenLootCyclingDetectionConfig;

static ZenLootCyclingDetectionConfig GetZenLootCyclingDetectionConfig()
{
	if (!g_ZenLootCyclingDetectionConfig) GetZenConfigRegister().RegisterConfig(ZenLootCyclingDetectionConfig);
	return g_ZenLootCyclingDetectionConfig;
}

modded class ZenConfigRegister
{
	override void RegisterPreload()
	{
		super.RegisterPreload(); 
		RegisterType(ZenLootCyclingDetectionConfig);
	}
}

class ZenLootCyclingDetectionConfig : ZenConfigBase
{
	// -------------------------
	// CONFIG SETTINGS
	// -------------------------
	override void OnRegistered()
	{
		g_ZenLootCyclingDetectionConfig = this;
	}
	
	override string    	GetCurrentVersion()   		{ return "1.29.1"; }
	override bool		ShouldLoadOnServer() 		{ return true; }
	override bool 		IsServerOnlyConfig()		{ return true; }
	override bool 		ShouldSaveOnShutdown()		{ return true; }
	
	override bool ReadJson(string path, out string err)
	{
		return JsonFileLoader<ZenLootCyclingDetectionConfig>.LoadFile(path, this, err);
	}

	override bool WriteJson(string path, out string err)
	{
		return JsonFileLoader<ZenLootCyclingDetectionConfig>.SaveFile(path, this, err);
	}

	// -------------------------
	// CONFIG VARIABLES
	// -------------------------
	bool Enabled;
	int SecondsBetweenPickupAndDrop;
	int SecondsTilResetCounter;
	int LootCycleCountForWarning;
	string LootCycleWarningTitle;
	string LootCycleWarningMessage;
	ref map<string, int> LootCyclingOffenders;

	// -------------------------
	// OVERRIDE FUNCTIONS
	// -------------------------
	override void SetDefaults()
	{
		Enabled = true;
		SecondsBetweenPickupAndDrop = 10;
		SecondsTilResetCounter = 1800;
		LootCycleCountForWarning = 10;
		LootCycleWarningTitle = "LOOT CYCLING";
		LootCycleWarningMessage = "Our automatic loot cycling detection system has flagged you for loot cycling.<br/><br/>If you are not loot cycling you can safely ignore this warning.<br/><br/><b><color rgba='255,255,60,255'>But if you <i>are</i> loot cycling, please stop now, as an admin will investigate your activity and repeat offenses could result in a ban.</color></b>";
		LootCyclingOffenders = new map<string, int>;
	}
	
	void IncrementLootCycler(string playerID, int increment, out int counter)
	{
		counter = 1;
		if (LootCyclingOffenders.Find(playerID, counter))
			counter = counter + increment;
		
		LootCyclingOffenders.Set(playerID, counter);
	}
}
