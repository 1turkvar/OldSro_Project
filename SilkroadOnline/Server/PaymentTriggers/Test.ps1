$ErrorActionPreference='Stop'
$testDB='OldSro_Paygate_'+[guid]::NewGuid().ToString('N')
function Connect-PaymentTest([string]$db) {
    $cn=[System.Data.SqlClient.SqlConnection]::new("Server=.;Database=$db;Integrated Security=True;TrustServerCertificate=True;Pooling=False")
    $cn.Open()
    return $cn
}
function Invoke-PaymentTest([string]$text,[string]$catalog=$testDB) {
    $cn=Connect-PaymentTest $catalog
    try {
        foreach($batch in ($text -split '(?im)^\s*GO\s*$')){
            if(!$batch.Trim()){continue}
            $cmd=$cn.CreateCommand()
            $cmd.CommandText=$batch
            $cmd.ExecuteScalar()
        }
    } finally {$cn.Dispose()}
}
function Test-Rejection([int]$expected,[string]$text){
    try { Invoke-PaymentTest $text;throw "Expected rejection $expected" }
    catch [System.Data.SqlClient.SqlException] {if($_.Exception.Number -ne $expected){throw}}
}
$created=$false
try {
    Invoke-PaymentTest "CREATE DATABASE [$testDB] COLLATE SQL_Latin1_General_CP1_CI_AS" master
    $created=$true
    Invoke-PaymentTest "ALTER DATABASE [$testDB] SET COMPATIBILITY_LEVEL=100" master
    Invoke-PaymentTest @'
CREATE TABLE dbo.tb_partnerInfo(partnerID varchar(10) NOT NULL PRIMARY KEY,balance int NULL DEFAULT 0,udate datetime NULL);
CREATE TABLE dbo.tb_paygate_trans(trans_ID int IDENTITY PRIMARY KEY,trans_date datetime DEFAULT GETDATE(),
    trans_type nvarchar(25),bank_id varchar(15),account_id varchar(15),order_no varchar(25),moneyValue int DEFAULT 0,
    beforeMoney int DEFAULT 0,afterMoney int DEFAULT 0,PG_TransID bigint);
CREATE TABLE dbo.SK_Silk(JID int PRIMARY KEY,silk_own int NOT NULL,silk_gift int NOT NULL DEFAULT 0);
INSERT dbo.tb_partnerInfo(partnerID,balance) VALUES('A',100),('B',500),('C',NULL),('D',2147483646),('E',0);
INSERT dbo.SK_Silk(JID,silk_own) VALUES(1,100),(2,200),(3,300),(4,400),(5,-2147483648);
GO
CREATE TRIGGER dbo.trgPaygate_Trans_Log ON dbo.tb_paygate_trans AFTER INSERT AS BEGIN SET NOCOUNT ON; END
GO
CREATE TRIGGER dbo._SK_SILK_TR_U ON dbo.SK_Silk AFTER UPDATE AS BEGIN SET NOCOUNT ON; END
'@
    # Before installation a local backup is optional. Only the known original definitions are accepted.
    $dir=Join-Path $PSScriptRoot '../../../build/PaymentTriggers-20261214'
    if(Test-Path "$dir/SRO_VT_ACCOUNT.sql"){
        foreach($kv in @{'SRO_VT_ACCOUNT'='8344E122C254EDE946D14732799A8244E93BEFBE21B409BBF30440000AD64323';
                       'SILKROAD_R_SHARD'='27C17495906F4886A0537A2333E5B5477E5BF574BF26F55823B27686DDB35E09'}.GetEnumerator()){
            $path=Join-Path $dir ($kv.Key+'.sql')
            if((Get-FileHash $path).Hash -ne $kv.Value){throw 'Unexpected baseline'}
            Invoke-PaymentTest ((Get-Content $path -Raw) -replace '^CREATE TRIGGER','ALTER TRIGGER')
        }
        Invoke-PaymentTest @'
BEGIN TRANSACTION;
INSERT dbo.tb_paygate_trans(trans_type,account_id,moneyValue) VALUES('ChargeMoney','A',20),('ChargeMoney','A',30);
IF (SELECT balance FROM dbo.tb_partnerInfo WHERE partnerID='A') NOT IN (120,130) THROW 51951,'Original defect not reproduced',1;
ROLLBACK;
'@
        Test-Rejection 208 'UPDATE dbo.SK_Silk SET silk_own=silk_own+2500'
        'PASS original Paygate lost a row; original Silk audit raised 208'
    }
    foreach($pass in 1,2){
        foreach($file in 'Account.sql','SilkAudit.sql'){Invoke-PaymentTest (Get-Content (Join-Path $PSScriptRoot $file) -Raw)}
    }
    Invoke-PaymentTest @'
INSERT dbo.tb_paygate_trans(trans_type,account_id,moneyValue,order_no,PG_TransID) VALUES
 ('ChargeMoney','A',20,'a1',1),('PurchaseSilk','B',40,'b1',1),('ChargeMoney','A',30,'a2',2),
 ('PurchaseSilk','A',90,'a3',3),('ChargeMoney','B',7,'b2',4),('Other','A',800,'o',NULL);
IF EXISTS(SELECT * FROM (VALUES('a1',100,120),('a2',120,150),('a3',150,60),('b1',500,460),('b2',460,467),('o',0,0))
    e(id,b,a) EXCEPT SELECT order_no,beforeMoney,afterMoney FROM dbo.tb_paygate_trans) THROW 51952,'Ledger mismatch',1;
IF NOT EXISTS(SELECT 1 FROM dbo.tb_partnerInfo WHERE partnerID='A' AND balance=60 AND udate IS NOT NULL)
 OR NOT EXISTS(SELECT 1 FROM dbo.tb_partnerInfo WHERE partnerID='B' AND balance=467) THROW 51953,'Closing mismatch',1;
BEGIN TRANSACTION;
INSERT dbo.tb_paygate_trans(trans_type,account_id,moneyValue) VALUES('ChargeMoney','A',200);
IF (SELECT balance FROM dbo.tb_partnerInfo WHERE partnerID='A')<>260 THROW 51954,'Single charge',1;
ROLLBACK;
INSERT dbo.tb_paygate_trans(trans_type,account_id,moneyValue) SELECT 'ChargeMoney','A',10 WHERE 1=0;
'@
    $insert="INSERT dbo.tb_paygate_trans(trans_type,account_id,moneyValue,PG_TransID) VALUES('ChargeMoney','B',5,44),"
    Test-Rejection 51831 ($insert+"('ChargeMoney','A',NULL,8)")
    Test-Rejection 51831 ($insert+"('PurchaseSilk','A',-3,8)")
    Test-Rejection 51832 ($insert+"('ChargeMoney','missing',1,9)")
    Test-Rejection 51832 ($insert+"('ChargeMoney','C',1,9)")
    Test-Rejection 51833 ($insert+"('ChargeMoney','A',20,1)")
    Test-Rejection 51833 ($insert+"('ChargeMoney','B',5,44)")
    Test-Rejection 51834 ($insert+"('ChargeMoney','D',4,10),('PurchaseSilk','D',4,11)")
    Invoke-PaymentTest @'
IF (SELECT COUNT(*) FROM dbo.tb_paygate_trans)<>6 OR (SELECT balance FROM dbo.tb_partnerInfo WHERE partnerID='B')<>467
 OR (SELECT balance FROM dbo.tb_partnerInfo WHERE partnerID='A')<>60 THROW 51955,'Partial failure',1;
UPDATE dbo.SK_Silk SET silk_own=CASE JID WHEN 1 THEN 135 WHEN 2 THEN 230 WHEN 3 THEN 2401 WHEN 4 THEN 399 ELSE 2147483647 END;
UPDATE dbo.SK_Silk SET silk_gift=2;
UPDATE dbo.SK_Silk SET silk_own=silk_own;
IF (SELECT COUNT(*) FROM dbo._LogEventSilk)<>3 OR EXISTS(
    SELECT * FROM (VALUES(1,100,135),(3,300,2401),(5,-2147483648,2147483647)) e(j,b,a)
    EXCEPT SELECT JID,BeforeSilk,AfterSilk FROM dbo._LogEventSilk) THROW 51956,'Audit mismatch',1;
BEGIN TRANSACTION;
UPDATE dbo.SK_Silk SET silk_own=silk_own+9 WHERE JID IN(1,2);
IF (SELECT COUNT(*) FROM dbo._LogEventSilk)<>5 THROW 51957,'Missing audit',1;
ROLLBACK;
IF (SELECT COUNT(*) FROM dbo._LogEventSilk)<>3 THROW 51958,'Audit not rolled back',1;
'@
    'PASS charge/purchase, mixed partners, single/empty, invalid batch, overflow, duplicate and rollback; 3 exact audit events'
    $a=Connect-PaymentTest $testDB
    $b=Connect-PaymentTest $testDB
    try {
        $q=$a.CreateCommand()
        $q.CommandText="BEGIN TRANSACTION; INSERT dbo.tb_paygate_trans(trans_type,account_id,moneyValue,PG_TransID) VALUES('ChargeMoney','E',9,101),('ChargeMoney','E',1,102)"
        [void]$q.ExecuteNonQuery()
        $q2=$b.CreateCommand()
        $q2.CommandText="INSERT dbo.tb_paygate_trans(trans_type,account_id,moneyValue,PG_TransID) VALUES('PurchaseSilk','E',4,103),('ChargeMoney','E',2,104)"
        $pending=$q2.ExecuteNonQueryAsync()
        Start-Sleep -Milliseconds 250
        if($pending.IsCompleted){throw 'Concurrent statement did not wait'}
        $q.CommandText='COMMIT'
        [void]$q.ExecuteNonQuery()
        [void]$pending.GetAwaiter().GetResult()
    } finally {$a.Dispose();$b.Dispose()}
    Invoke-PaymentTest @'
IF (SELECT balance FROM dbo.tb_partnerInfo WHERE partnerID='E')<>8 OR EXISTS(
 SELECT * FROM (VALUES(0,9),(9,10),(10,6),(6,8)) e(b,a) EXCEPT
 SELECT beforeMoney,afterMoney FROM dbo.tb_paygate_trans WHERE account_id='E') THROW 51959,'Concurrent ledger mismatch',1;
'@
    'PASS two SQL connections serialized balances 0 -> 9 -> 10 -> 6 -> 8'
    Test-Rejection 51841 'UPDATE dbo.SK_Silk SET JID=6,silk_own=8888 WHERE JID=1'
    Invoke-PaymentTest @'
INSERT dbo.SK_Silk(JID,silk_own) SELECT 100+x,0 FROM (VALUES(30),(50),(100),(200),(300),(400),(500),(700),(1000),(1500),(2000)) v(x);
UPDATE dbo.SK_Silk SET silk_own=JID-100 WHERE JID>100;
IF (SELECT COUNT(*) FROM dbo._LogEventSilk)<>3 THROW 51960,'Unexpected exempt event',1;
;WITH digits AS (SELECT d FROM (VALUES(0),(1),(2),(3),(4),(5),(6),(7),(8),(9)) v(d))
INSERT dbo.tb_paygate_trans(trans_type,account_id,moneyValue)
SELECT 'ChargeMoney','E',1 FROM digits a CROSS JOIN digits b CROSS JOIN digits c;
IF (SELECT balance FROM dbo.tb_partnerInfo WHERE partnerID='E')<>1008 OR EXISTS(
    SELECT 1 FROM (SELECT beforeMoney,afterMoney,LAG(afterMoney,1,0) OVER(ORDER BY trans_ID) prev
    FROM dbo.tb_paygate_trans WHERE account_id='E') x WHERE x.prev<>x.beforeMoney)
    THROW 51961,'Bulk insert chain failed',1;
'@
    'PASS 11 exempt Silk amounts, JID guard and 1000-row ledger'
} finally {
    if($created -and $testDB -match '^OldSro_Paygate_[a-f0-9]{32}$'){
        Invoke-PaymentTest "DROP DATABASE [$testDB]" master
    }
}
