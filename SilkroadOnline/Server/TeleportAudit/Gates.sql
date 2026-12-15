-- Parameters @apply and @undo are supplied by Install.ps1.
SET NOCOUNT ON;
SET XACT_ABORT ON;
SET LOCK_TIMEOUT 5000;
IF DB_NAME()<>'SRO_VT_SHARD' OR @@TRANCOUNT<>0 THROW 52200,'Unexpected database or transaction',1;

DECLARE @gates TABLE(id int PRIMARY KEY,code varchar(129),world int,region int,x int,y int,z int,config int);
INSERT @gates VALUES
 (200,'GATE_ARENA_GNGWC_A_GATE',62,28115,846,640,366,418),
 (201,'GATE_ARENA_GNGWC_B_GATE',62,28371,1384,640,168,419),
 (202,'GATE_ARENA_GNGWC_C_GATE',62,28116,1268,640,1559,420),
 (203,'GATE_ARENA_GNGWC_D_GATE',62,27860,704,640,1722,421),
 (204,'GATE_ARENA_EVENT_GHOST_A_GATE',85,28120,1276,221,219,422),
 (205,'GATE_ARENA_EVENT_GHOST_B_GATE',85,28120,1276,221,219,423);
DECLARE @routes TABLE(src int PRIMARY KEY,dst int,region int);
INSERT @routes VALUES(7,8,24758),(34,8,24758),(168,164,19019),(169,164,19019),(170,164,19019);
DECLARE @desired int=CASE WHEN @undo=1 THEN 1 ELSE 0 END,@changed int;

BEGIN TRY
    BEGIN TRANSACTION;
    IF (SELECT COUNT(*) FROM @gates g
        JOIN dbo._RefTeleport t WITH(UPDLOCK,HOLDLOCK) ON t.ID=g.id AND t.CodeName128 COLLATE DATABASE_DEFAULT=g.code
        JOIN dbo._RefGame_World w WITH(HOLDLOCK) ON w.ID=g.world
        JOIN dbo._RefGame_World_Config c WITH(HOLDLOCK) ON c.ID=g.config AND c.Service=0
            AND c.GroupCodeName128=w.ConfigGroupCodeName128 COLLATE DATABASE_DEFAULT AND c.Value COLLATE DATABASE_DEFAULT=g.code
        WHERE t.GenWorldID=g.world AND t.GenRegionID=g.region AND t.Service IN (0,1)
          AND t.FixedService=1 AND t.AssocRefObjID=0 AND t.CanBeResurrectPos=0 AND t.CanGotoResurrectPos=0
          AND t.GenPos_X=g.x AND t.GenPos_Y=g.y AND t.GenPos_Z=g.z)<>6
        THROW 52201,'Gate definitions or event configuration changed',1;
    IF EXISTS(SELECT 1 FROM dbo._RefTeleport t WHERE t.ID BETWEEN 200 AND 205 GROUP BY t.Service HAVING COUNT(*)<>6)
        THROW 52202,'Mixed gate status',1;
    IF EXISTS(SELECT 1 FROM dbo._RefRegion r WITH(HOLDLOCK) JOIN @gates g ON g.region=r.wRegionID)
       OR EXISTS(SELECT 1 FROM dbo._RefInstance_World_Region WITH(HOLDLOCK) WHERE WorldID IN (62,85))
       OR EXISTS(SELECT 1 FROM dbo._RefInstance_World_Start_Pos WITH(HOLDLOCK) WHERE WorldID IN (62,85))
       OR EXISTS(SELECT 1 FROM dbo._RefGameWorldBindGameWorldGroup WITH(HOLDLOCK) WHERE GameWorldID IN (62,85) AND Service<>0)
       OR EXISTS(SELECT 1 FROM dbo._RefGame_World_Config c WITH(HOLDLOCK) WHERE c.Service<>0
           AND (c.GroupCodeName128 IN ('GROUP_ARENA_GNGWC','GROUP_EVENT_GHOST') OR c.Value COLLATE DATABASE_DEFAULT IN (SELECT code FROM @gates)))
       OR EXISTS(SELECT 1 FROM dbo._RefGameWorldGroup_Config c WITH(HOLDLOCK) JOIN @gates g ON c.Value COLLATE DATABASE_DEFAULT=g.code WHERE c.Service<>0)
       OR EXISTS(SELECT 1 FROM dbo._RefTeleLink WITH(HOLDLOCK) WHERE OwnerTeleport BETWEEN 200 AND 205 OR TargetTeleport BETWEEN 200 AND 205)
       OR EXISTS(SELECT 1 FROM dbo._RefSiegeFortress f WITH(HOLDLOCK) JOIN @gates g ON g.code=f.LinkedTeleportCodeName COLLATE DATABASE_DEFAULT)
       OR EXISTS(SELECT 1 FROM dbo._Char WITH(HOLDLOCK) WHERE AppointedTeleport BETWEEN 200 AND 205)
        THROW 52203,'New region or dependent gate reference',1;

    IF (SELECT COUNT(*) FROM @routes e
        JOIN dbo._RefTeleport o ON o.ID=e.src AND o.Service<>0 AND o.GenRegionID=0 AND o.AssocRefObjID>0
        JOIN dbo._RefObjCommon obj ON obj.ID=o.AssocRefObjID AND obj.Service<>0
        JOIN dbo._RefTeleLink l ON l.OwnerTeleport=e.src AND l.TargetTeleport=e.dst AND l.Service<>0
        JOIN dbo._RefTeleport d ON d.ID=e.dst AND d.Service<>0 AND d.GenRegionID=e.region
        JOIN dbo._RefRegion r ON r.wRegionID=d.GenRegionID)<>5
       OR EXISTS(SELECT 1 FROM dbo._RefTeleLink WHERE Service<>0 AND TargetTeleport IN (SELECT src FROM @routes))
        THROW 52204,'Source-only routes changed',1;

    UPDATE t SET Service=@desired
    FROM dbo._RefTeleport t JOIN @gates g ON g.id=t.ID
    WHERE t.Service<>@desired;
    SET @changed=@@ROWCOUNT;
    IF @changed NOT IN (0,6) OR (SELECT COUNT(*) FROM dbo._RefTeleport WHERE ID BETWEEN 200 AND 205 AND Service=@desired)<>6
        THROW 52205,'Gate write mismatch',1;
    IF EXISTS(SELECT 1 FROM dbo._RefTeleLink l
        LEFT JOIN dbo._RefTeleport o ON o.ID=l.OwnerTeleport AND o.Service<>0
        LEFT JOIN dbo._RefTeleport d ON d.ID=l.TargetTeleport AND d.Service<>0
        LEFT JOIN dbo._RefRegion r ON r.wRegionID=d.GenRegionID
        WHERE l.Service<>0 AND (o.ID IS NULL OR r.wRegionID IS NULL))
       OR EXISTS(SELECT 1 FROM dbo._RefGame_World_Config c
        LEFT JOIN dbo._RefTeleport t ON t.CodeName128=c.Value COLLATE DATABASE_DEFAULT AND t.Service<>0
        LEFT JOIN dbo._RefRegion r ON r.wRegionID=t.GenRegionID
        WHERE c.Service<>0 AND c.ValueCodeName128 LIKE 'REF_TELEPORT_BATTLE_ARENA%' AND r.wRegionID IS NULL)
        THROW 52206,'Unresolved active destination',1;
    IF @apply=1 COMMIT TRANSACTION;
    ELSE ROLLBACK TRANSACTION;
    SELECT @changed;
END TRY
BEGIN CATCH
    IF XACT_STATE()<>0 ROLLBACK TRANSACTION;
    THROW;
END CATCH;
