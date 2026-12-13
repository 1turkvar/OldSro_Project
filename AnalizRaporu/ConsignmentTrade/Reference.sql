-- Read-only. Local reference databases, not part of the simulation.
SELECT name FROM SRO_VT_SHARD.sys.objects WHERE name LIKE '%ConsignmentTrade%';
SELECT Service,ID,CodeName128,NameStrID128,TypeID1,TypeID2,TypeID3,TypeID4
FROM SRO_VT_SHARD.dbo._RefObjCommon WHERE CodeName128='ITEM_TRADE_SPECIAL_BOX';
GO
USE SR_R_Shard1;
GO
SELECT name FROM sys.objects WHERE name LIKE '%ConsignmentTrade%';
SELECT Service,ID,CodeName128,NameStrID128,TypeID1,TypeID2,TypeID3,TypeID4
FROM dbo._RefObjCommon WHERE CodeName128='ITEM_TRADE_SPECIAL_BOX';
SELECT Service,CodeName128,Value FROM dbo._RefShardContentConfig WHERE CodeName128 LIKE 'NEW_TRADE%';
SELECT OBJECT_NAME(object_id) AS ProcName,definition FROM sys.sql_modules
WHERE OBJECT_NAME(object_id) IN ('_Invest_ConsignmentTrade','_GetReward_ConsignmentTrade');

