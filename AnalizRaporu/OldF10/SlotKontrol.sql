SET NOCOUNT ON;
WITH Tabs AS (
 SELECT s.ID ShopID,t.CodeName128 TabName, ROW_NUMBER() OVER(PARTITION BY s.ID ORDER BY t.ID)-1 TabNo
 FROM dbo._RefMappingShopGroup mg JOIN dbo._RefShop s ON mg.RefShopCodeName=s.CodeName128
 JOIN dbo._RefMappingShopWithTab mt ON s.CodeName128=mt.RefShopCodeName
 JOIN dbo._RefShopTab t ON mt.RefTabGroupCodeName=t.RefTabGroupCodeName
 WHERE mg.RefShopGroupCodeName='GROUP_MALL' AND mg.Service=1 AND s.Service=1 AND mt.Service=1 AND t.Service=1
), Goods AS (
 SELECT t.*,g.RefPackageItemCodeName Package,g.SlotIndex ActualSlot,
 ROW_NUMBER() OVER(PARTITION BY t.ShopID,t.TabName ORDER BY g.SlotIndex)-1 OldIndex
 FROM Tabs t JOIN dbo._RefShopGoods g ON t.TabName=g.RefTabCodeName
 JOIN dbo._RefPackageItem p ON p.CodeName128=g.RefPackageItemCodeName
 WHERE g.Service=1 AND p.Service=1
)
SELECT a.ShopID,a.TabNo,a.TabName,a.OldIndex,a.ActualSlot,a.Package,
 ISNULL(b.Package,'EMPTY') AS ServerPackage,
 CASE WHEN b.Package IS NULL THEN '0x1809' WHEN a.Package<>b.Package THEN '0x18AB' ELSE 'MATCH' END AS SlotCheck
FROM Goods a LEFT JOIN Goods b ON b.ShopID=a.ShopID AND b.TabName=a.TabName AND b.ActualSlot=a.OldIndex
ORDER BY a.ShopID,a.TabNo,a.OldIndex;
