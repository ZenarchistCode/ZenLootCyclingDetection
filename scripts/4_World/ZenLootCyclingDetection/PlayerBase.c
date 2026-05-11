modded class PlayerBase
{
	protected int m_ZenCurrentLootCycleCounter;
	protected int m_ZenTotalLootCycleCounter;
	protected int m_ZenLastLootDropTimestamp;
	
	void PlayerBase()
	{
		m_ZenCurrentLootCycleCounter = 0;
		m_ZenTotalLootCycleCounter = 0;
		m_ZenLastLootDropTimestamp = 0;
	}
	
	void IncreaseZenLootCycleCounter()
	{
		int timestamp = CF_Date.Now().GetTimestamp();
		if (timestamp - m_ZenLastLootDropTimestamp > GetZenLootCyclingDetectionConfig().SecondsTilResetCounter)
		{
			m_ZenCurrentLootCycleCounter = 0;
		}
		
		m_ZenCurrentLootCycleCounter++;
		m_ZenLastLootDropTimestamp = timestamp;

		if (m_ZenCurrentLootCycleCounter >= GetZenLootCyclingDetectionConfig().LootCycleCountForWarning)
		{
			int totalCount;
			GetZenLootCyclingDetectionConfig().IncrementLootCycler(GetIdentity().GetId(), m_ZenCurrentLootCycleCounter, totalCount);
			
			NotificationSystem.SendNotificationToPlayerIdentityExtended(GetIdentity(), 30, GetZenLootCyclingDetectionConfig().LootCycleWarningTitle, GetZenLootCyclingDetectionConfig().LootCycleWarningMessage, "set:dayz_inventory image:hands");
			Error("Player " + GetCachedName() + " / " + GetCachedID() + " has potentially loot cycled " + m_ZenTotalLootCycleCounter + "x this session and " + totalCount + " total times.");
		
			m_ZenTotalLootCycleCounter = m_ZenTotalLootCycleCounter + m_ZenCurrentLootCycleCounter;
			m_ZenCurrentLootCycleCounter = 0;
		}
	}

	int GetZenLootCycleCounter()
	{
		return m_ZenTotalLootCycleCounter;
	}
}
