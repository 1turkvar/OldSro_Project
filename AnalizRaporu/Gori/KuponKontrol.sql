-- SQL Server, salt okunur. Her iki shard yerel kurulumda mevcut.
SET NOCOUNT ON;
USE [SRO_VT_SHARD];
SELECT o.ID,o.CodeName128,o.Service,o.TypeID4,i.Desc1_128,i.Desc2_128
FROM dbo._RefObjCommon o JOIN dbo._RefObjItem i ON i.ID=o.Link
WHERE o.TypeID1=3 AND o.TypeID2=3 AND o.TypeID3=14 ORDER BY o.ID;

SELECT m.NPC_ID,o.CodeName128,m.SelectionGachaID,m.WasteGachaID
FROM dbo._RefGachaNpcMap m JOIN dbo._RefObjCommon o ON o.ID=m.NPC_ID WHERE m.Service=1;
SELECT g.Set_ID,k.CodeName128,COUNT(*) AS ActiveRows,COUNT(DISTINCT g.RefItemID) AS Rewards,
       SUM(CASE WHEN c.ID IS NULL THEN 1 ELSE 0 END) AS MissingRefs
FROM dbo._RefGachaItemSet g LEFT JOIN dbo._RefObjCommon c ON c.ID=g.RefItemID
LEFT JOIN dbo._RefGachaCode k ON k.GachaSetID=g.Set_ID
WHERE g.Service=1 GROUP BY g.Set_ID,k.CodeName128;

-- Sadece toplu sayım, oyuncu veya hesap bilgisi döndürmez.
SELECT i.RefItemID AS CouponID,i.MagParam1 AS RewardID,c.CodeName128,i.MagParam2 AS Quantity,
       COUNT(*) AS InventoryRows
FROM dbo._Items i JOIN dbo._Inventory v ON v.ItemID=i.ID64
LEFT JOIN dbo._RefObjCommon c ON c.ID=i.MagParam1
WHERE i.RefItemID IN (9239,9240)
GROUP BY i.RefItemID,i.MagParam1,c.CodeName128,i.MagParam2;

SELECT name,type_desc FROM sys.objects WHERE name IN
('_RefGift_ExchangeCoupon','_RefGift_ExchangeItem','_ExchangeItem_Payment_Data','_EXCHANGE_ITEM_BY_COUPON');
USE [SR_R_Shard1];
SELECT g.CouponIndex,g.Service,g.RefItemID,o.CodeName128,g.ExchangeType,p.ID AS ProjectID,
       (SELECT COUNT(*) FROM dbo._RefGift_ExchangeItem r WHERE r.CouponIndex=g.CouponIndex) AS Rewards
FROM dbo._RefGift_ExchangeCoupon g LEFT JOIN dbo._RefObjCommon o ON o.ID=g.RefItemID
LEFT JOIN SRO_VT_SHARD.dbo._RefObjCommon p ON p.CodeName128 COLLATE DATABASE_DEFAULT=o.CodeName128
ORDER BY g.CouponIndex;
SELECT CouponIndex,RefItemID,ItemStack,ItemCount,ItemRatio,MagicType,MagicValue,RentCodeName
FROM dbo._RefGift_ExchangeItem ORDER BY CouponIndex,RefItemID;
SELECT DISTINCT referenced_entity_name FROM sys.sql_expression_dependencies
WHERE referencing_id=OBJECT_ID('dbo._EXCHANGE_ITEM_BY_COUPON');
