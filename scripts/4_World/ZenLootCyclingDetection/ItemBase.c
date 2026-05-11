modded class ItemBase 
{
    override void OnItemLocationChanged(EntityAI old_owner, EntityAI new_owner)
	{
		super.OnItemLocationChanged(old_owner, new_owner);
		
		// Ignore client
		if (!g_Game.IsDedicatedServer())
			return; 

		// Ignore script-spawned items
        if (!WasZenCECreated())
            return; 
		
		#ifdef ZenModPack
		if (!ZenModEnabled("ZenLootCyclingDetection"))
			return;
		#endif

		// Check if enabled
		if (!GetZenLootCyclingDetectionConfig().Enabled)
			return;

		// If new owner is not null, item was not dropped onto the ground.
		if (new_owner != null)
			return;

		// If old owner is null, it wasn't dropped by a player.
		if (old_owner == null)
			return;

		PlayerBase player = PlayerBase.Cast(old_owner);
		if (!player)
			player = PlayerBase.Cast(old_owner.GetHierarchyRootPlayer());

		// If it was not dropped by a player, nothing to log.
		if (!player)
			return;
		
        int itemTouchedAge = CF_Date.Now().GetTimestamp() - GetZenFirstTouchedTimestamp();
        if (itemTouchedAge < GetZenLootCyclingDetectionConfig().SecondsBetweenPickupAndDrop)
        {
			player.IncreaseZenLootCycleCounter();
        }
	}
}
