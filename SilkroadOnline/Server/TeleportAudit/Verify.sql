IF DB_NAME()<>'SRO_VT_SHARD' THROW 52207,'Wrong database',1;
SELECT t.ID,t.Service,t.GenRegionID,t.FixedService,l.TargetTeleport,d.GenRegionID AS TargetRegion
FROM dbo._RefTeleport t LEFT JOIN dbo._RefTeleLink l ON l.OwnerTeleport=t.ID AND l.Service<>0
LEFT JOIN dbo._RefTeleport d ON d.ID=l.TargetTeleport AND d.Service<>0
WHERE t.ID IN (7,34,168,169,170,200,201,202,203,204,205) ORDER BY t.ID;
SELECT COUNT(*) AS ActiveLinks,COUNT(r.wRegionID) AS ValidDestinations
FROM dbo._RefTeleLink l LEFT JOIN dbo._RefTeleport t ON t.ID=l.TargetTeleport AND t.Service<>0
LEFT JOIN dbo._RefRegion r ON r.wRegionID=t.GenRegionID WHERE l.Service<>0;
SELECT COUNT(*) AS ArenaSettings,COUNT(r.wRegionID) AS ValidGates
FROM dbo._RefGame_World_Config c LEFT JOIN dbo._RefTeleport t ON t.CodeName128=c.Value AND t.Service<>0
LEFT JOIN dbo._RefRegion r ON r.wRegionID=t.GenRegionID
WHERE c.Service<>0 AND c.ValueCodeName128 LIKE 'REF_TELEPORT_BATTLE_ARENA%';
SELECT COUNT(*) AS RemainingInvalid FROM dbo._RefTeleport t
WHERE t.Service<>0 AND t.GenRegionID<>0 AND NOT EXISTS(SELECT 1 FROM dbo._RefRegion r WHERE r.wRegionID=t.GenRegionID);
SELECT COUNT(*),CHECKSUM_AGG(BINARY_CHECKSUM(*)) FROM dbo._RefTeleport WHERE ID NOT BETWEEN 200 AND 205;
