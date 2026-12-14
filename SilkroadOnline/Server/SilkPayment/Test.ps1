$ErrorActionPreference='Stop'
$tag=[guid]::NewGuid().ToString('N')
$shard="SilkShard_$tag"
$account="SilkAccount_$tag"
$created=@()
function Connect-SilkTest($name) {
    $c=[System.Data.SqlClient.SqlConnection]::new("Server=.;Database=$name;Integrated Security=True;TrustServerCertificate=True;Pooling=False")
    $c.Open()
    return $c
}
function Invoke-SilkTest($name,$text) {
    $cn=Connect-SilkTest $name
    try {
        foreach($part in ($text -split '(?im)^\s*GO\s*$')) {
            if(!$part.Trim()){continue}
            $cmd=$cn.CreateCommand()
            $cmd.CommandText=$part.Replace('SRO_VT_ACCOUNT.',"[$account].")
            [void]$cmd.ExecuteNonQuery()
        }
    } finally { $cn.Dispose() }
}
try {
    foreach($name in @($account,$shard)) {
        Invoke-SilkTest master "CREATE DATABASE [$name] COLLATE SQL_Latin1_General_CP1_CI_AS"
        $created+=$name
        Invoke-SilkTest master "ALTER DATABASE [$name] SET COMPATIBILITY_LEVEL=100"
    }
    Invoke-SilkTest $account @'
CREATE TABLE dbo.SK_Silk(JID int NOT NULL,silk_own int NOT NULL,silk_gift int NOT NULL,silk_point int NOT NULL);
CREATE TABLE dbo.SK_PackageItemSaleLog(ID int IDENTITY PRIMARY KEY,JID int,ShardID int,CharID int,PackageItemID int,Silk_Own int,Silk_Gift int,Silk_Point int,IP int,RegDate smalldatetime);
INSERT dbo.SK_Silk VALUES(1,100,30,20),(2,10,0,0);
'@
    Invoke-SilkTest $account (Get-Content "$PSScriptRoot/Account.sql" -Raw)
    Invoke-SilkTest $shard @'
CREATE TABLE dbo._User(UserJID int,CharID int PRIMARY KEY);
CREATE TABLE dbo._Char(CharID int PRIMARY KEY,InventorySize int,Deleted bit,CharName16 varchar(16));
CREATE TABLE dbo._Inventory(CharID int,Slot tinyint,ItemID bigint,PRIMARY KEY(CharID,Slot));
CREATE TABLE dbo._Items(ID64 bigint IDENTITY PRIMARY KEY,RefItemID int,Data int,OptLevel int,Variance bigint,Serial64 bigint);
CREATE TABLE dbo._RefObjCommon(ID int PRIMARY KEY,CodeName128 varchar(129),Service int,TypeID1 tinyint,TypeID2 tinyint,TypeID3 tinyint,TypeID4 tinyint,Bionic bit);
CREATE TABLE dbo._RefPackageItem(ID int PRIMARY KEY,CodeName128 varchar(129),Service int);
CREATE TABLE dbo._RefShopGroup(ID int,CodeName128 varchar(129));
CREATE TABLE dbo._ShopItemStockQuantity(StockQuantity int,RefShopGroupCodeName varchar(129) COLLATE Korean_Wansung_CI_AS,RefPackageItemCodeName varchar(129) COLLATE Korean_Wansung_CI_AS);
CREATE TABLE dbo._RefScrapOfPackageItem([Index] int,Service int,RefPackageItemCodeName varchar(129),RefItemCodeName varchar(129),
    OptLevel tinyint,Variance bigint,Data int,MagParamNum tinyint,MagParam1 bigint,MagParam2 bigint,MagParam3 bigint,MagParam4 bigint,
    MagParam5 bigint,MagParam6 bigint,MagParam7 bigint,MagParam8 bigint,MagParam9 bigint,MagParam10 bigint,MagParam11 bigint,MagParam12 bigint);
INSERT dbo._User VALUES(1,7),(2,8);
INSERT dbo._Char VALUES(7,30,0,'Test'),(8,30,0,'Race');
INSERT dbo._Inventory VALUES(7,13,0),(7,14,0),(7,15,0),(7,16,0),(7,17,0),(7,18,0),(7,19,0),(7,20,0),(8,13,0),(8,14,0);
INSERT dbo._RefObjCommon VALUES(101,'A',1,3,3,1,1,0),(102,'B',1,3,1,1,1,0);
INSERT dbo._RefPackageItem VALUES(9,'Pack',1),(10,'Both',1);
INSERT dbo._RefShopGroup VALUES(3,'Mall');
INSERT dbo._ShopItemStockQuantity VALUES(2,'Mall','Pack'),(1,'Mall','Both');
INSERT dbo._RefScrapOfPackageItem([Index],Service,RefPackageItemCodeName,RefItemCodeName,OptLevel,Variance,Data,MagParamNum)
VALUES(1,1,'Pack','A',0,0,0,0),(2,1,'Both','A',0,0,1,0),(3,1,'Both','B',2,123,90,0);
CREATE TABLE dbo._LatestItemSerial(LatestItemSerial bigint NOT NULL);
INSERT dbo._LatestItemSerial VALUES(10000);
CREATE TABLE dbo._ItemPool(ItemID bigint PRIMARY KEY,InUse bit);
CREATE TABLE dbo._BindingOptionWithItem(nItemDBID bigint);
ALTER TABLE dbo._Items ADD MagParamNum tinyint,CreaterName varchar(64),
    MagParam1 bigint,MagParam2 bigint,MagParam3 bigint,MagParam4 bigint,MagParam5 bigint,MagParam6 bigint,
    MagParam7 bigint,MagParam8 bigint,MagParam9 bigint,MagParam10 bigint,MagParam11 bigint,MagParam12 bigint;
GO
'@
    # Copy procedure definitions only. Never execute shop operations on the source database.
    $src=Connect-SilkTest SRO_VT_SHARD
    try {
        foreach($proc in '_GetLatestItemSerial','_STRG_ALLOC_ITEM_NoTX','_STRG_MINIMAL_CHECK_VALIDITY','_STRG_ADD_EXPENDABLE_NoTX','_STRG_ADD_EQUIP_NORMAL_NoTX','_STRG_ADD_ITEM_MAGIC_NoTX','_STRG_ADD_ALCHEMYSTONE_NoTX','_GetScrapItemCount','_GetNeededSlotCountByBuyPackageItem','_STRG_ADD_PACKAGEITEM_CORE','_STRG_ADD_PACKAGEITEM_WITH_STOCKQUANTITY','_STRG_ADD_PACKAGEITEM') {
            $q=$src.CreateCommand()
            $q.CommandText="SELECT OBJECT_DEFINITION(OBJECT_ID('dbo.$proc'))"
            $def=$q.ExecuteScalar()
            if (!$def -or $def -is [DBNull]) {throw "Missing $proc"}
            Invoke-SilkTest $shard ($def -replace '(?im)^\s*ALTER\s+PROCEDURE','CREATE PROCEDURE')
        }
    } finally {$src.Dispose()}
    foreach($pass in 1,2) {Invoke-SilkTest $shard (Get-Content "$PSScriptRoot/Shard.sql" -Raw)}
    Invoke-SilkTest $shard (Get-Content "$PSScriptRoot/Cases.sql" -Raw)
    'PASS: installs, payments, failures, legacy outputs, stock and receipt tests'
    $cn=Connect-SilkTest $shard
    $cn2=Connect-SilkTest $shard
    try {
        $cmd=$cn.CreateCommand()
        $cmd.CommandText="EXEC dbo._SilkPurchase 2,8,9,1,NULL,10,0,0,'$([guid]::NewGuid())','0D00000065'"
        $cmd2=$cn2.CreateCommand()
        $cmd2.CommandText="EXEC dbo._SilkPurchase 2,8,9,1,NULL,10,0,0,'$([guid]::NewGuid())','0E00000065'"
        $t1=$cmd.ExecuteNonQueryAsync()
        $t2=$cmd2.ExecuteNonQueryAsync()
        [void]$t1.GetAwaiter().GetResult()
        [void]$t2.GetAwaiter().GetResult()
        $cmd.CommandText="SELECT COUNT(*) FROM dbo._Inventory WHERE CharID=8 AND ItemID>0"
        if ($cmd.ExecuteScalar() -ne 1) {throw 'Concurrent delivery count'}
        $cmd.CommandText="SELECT COUNT(*) FROM [$account].dbo.SK_PackageItemSaleLog WHERE JID=2"
        if ($cmd.ExecuteScalar() -ne 1) {throw 'Concurrent log count'}
        $cmd.CommandText="SELECT silk_own FROM [$account].dbo.SK_Silk WHERE JID=2"
        if ($cmd.ExecuteScalar() -ne 0) {throw 'Concurrent balance'}
        $cmd.CommandText="EXEC dbo._SilkPurchase 1,7,9,1,NULL,1,0,0,'$([guid]::NewGuid())','1300000065'"
        $r=$cmd.ExecuteReader()
        $types=@('tinyint','int','bigint','bigint','int','tinyint','tinyint')
        if($r.FieldCount -ne 7){throw 'Result column count'}
        for($i=0;$i -lt 7;$i++){if($r.GetDataTypeName($i) -ne $types[$i]){throw "Result type $i"}}
        $rows=0
        while($r.Read()){$rows++}
        if($rows -ne 4 -or $r.NextResult()){throw 'Result rows'}
        $r.Close()
        'PASS: two SQL connections, one affordable purchase; 7 columns, 27 bytes, 4 rows'
    } finally {$cn.Dispose();$cn2.Dispose()}
} finally {
    foreach($name in $created) {
        if ($name -notin @("SilkShard_$tag","SilkAccount_$tag")) {throw 'Invalid test catalog'}
        Invoke-SilkTest master "DROP DATABASE [$name]"
    }
}
