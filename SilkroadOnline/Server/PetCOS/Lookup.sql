-- SRO_VT_SHARD. SourceKind 0 = character, 1 = summon item in bag, 2 = account chest.
CREATE OR ALTER FUNCTION dbo._CharacterCOS(@CharID int)
RETURNS TABLE
AS RETURN
(
    WITH owned AS (
        SELECT c.ID AS COSID,0 AS SourceKind,0 AS SortSlot
        FROM dbo._CharCOS c
        WHERE c.OwnerCharID=@CharID AND c.ID>0
        UNION ALL
        SELECT c.ID,v.SourceKind,v.Slot
        FROM (
            SELECT 1 AS SourceKind,Slot,ItemID FROM dbo._Inventory WHERE CharID=@CharID AND Slot>=13
            UNION ALL
            SELECT 2,h.Slot,h.ItemID FROM dbo._Chest h
            JOIN dbo._User u ON u.UserJID=h.UserJID WHERE u.CharID=@CharID
        ) v
        JOIN dbo._Items i ON i.ID64=v.ItemID AND v.ItemID>0
        JOIN dbo._RefObjCommon r ON r.ID=i.RefItemID AND r.TypeID1=3 AND r.TypeID2=2 AND r.TypeID3=1
        JOIN dbo._CharCOS c ON c.ID=i.Data AND c.ID>0 AND c.OwnerCharID=0
    )
    SELECT o.COSID,MIN(o.SourceKind) AS SourceKind,MIN(o.SortSlot) AS SortSlot
    FROM owned o JOIN dbo._Char p ON p.CharID=@CharID AND p.CharID>0 AND p.Deleted=0
    GROUP BY o.COSID
    HAVING COUNT_BIG(*)=1
);
GO
CREATE OR ALTER PROCEDURE dbo._GetEngagedCOSID
    @CharName varchar(64), @RequestedID int=0
AS
BEGIN
    SET NOCOUNT ON;
    DECLARE @char int,@cos int,@matches int;
    SELECT @char=CharID FROM dbo._Char WHERE CharName16=@CharName AND CharID>0 AND Deleted=0;
    IF @@ROWCOUNT<>1 RETURN -1;
    -- Explicit pet detail may inspect a stored summon item; the active inventory never may.
    IF @RequestedID>0
    BEGIN
        IF EXISTS(SELECT 1 FROM dbo._CharacterCOS(@char) WHERE COSID=@RequestedID)
            RETURN @RequestedID;
        RETURN 0;
    END;
    IF ISNULL(@RequestedID,-1)<>0 RETURN 0;
    SELECT @matches=COUNT(*),@cos=MIN(c.ID)
    FROM dbo._CharacterCOS(@char) o
    JOIN dbo._CharCOS c ON c.ID=o.COSID
    JOIN dbo._RefObjCommon r ON r.ID=c.RefCharID AND r.TypeID1=1 AND r.TypeID2=2 AND r.TypeID3=3
    JOIN dbo._RefObjChar a ON a.ID=r.Link AND a.InventorySize>0
    WHERE o.SourceKind IN (0,1) AND (c.State & 3)=3
      AND EXISTS(SELECT 1 FROM dbo._InvCOS v WHERE v.COSID=c.ID);
    IF @matches=1 RETURN @cos;
    RETURN 0;
END;
GO
-- Called only inside the existing character removal transaction. Item-owned pets are not direct children.
CREATE OR ALTER PROCEDURE dbo._DeleteOwnedCOS_NoTX @Owner int
AS
BEGIN
    SET NOCOUNT ON;
    IF ISNULL(@Owner,0)<=0 OR XACT_STATE()<>1 RETURN -1;
    DECLARE @cos int,@status int;
    WHILE 1=1
    BEGIN
        SET @cos=NULL;
        SELECT TOP(1) @cos=ID FROM dbo._CharCOS WITH(UPDLOCK,HOLDLOCK)
        WHERE OwnerCharID=@Owner AND ID>0 ORDER BY ID;
        IF @cos IS NULL BREAK;
        EXEC @status=dbo._DeleteCharCOS_NoTX @cos;
        IF ISNULL(@status,0)<>1 OR EXISTS(SELECT 1 FROM dbo._CharCOS WHERE ID=@cos) RETURN -2;
    END;
    RETURN 1;
END;
GO
