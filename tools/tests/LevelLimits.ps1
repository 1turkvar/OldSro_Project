$ErrorActionPreference='Stop'
Set-Location (Join-Path $PSScriptRoot '..\..')
cmd /c 'call toolchain\env.cmd && cl /nologo /D_WIN32_WINNT=0x0501 /EHsc /MT /Fobuild\LevelLimits.obj /Febuild\LevelLimits.exe tools\tests\LevelLimits.cpp odbc32.lib'
if($LASTEXITCODE){throw 'VC8 build failed'}
$db='LevelLimitsTest_'+[guid]::NewGuid().ToString('N')
$conn=[System.Data.SqlClient.SqlConnection]::new('Server=(localdb)\MSSQLLocalDB;Database=master;Integrated Security=True;Pooling=False')
$conn.Open()
function Invoke-LevelSql([string]$sql){
    $command=$conn.CreateCommand()
    $command.CommandText=$sql
    try { $command.ExecuteScalar() } finally { $command.Dispose() }
}
function Assert-LevelFailure([string]$sql,[string]$match){
    try { Invoke-LevelSql $sql } catch { if($_.Exception.InnerException.Number -eq 229 -and $match.StartsWith('229')){ return }; if($_.Exception.Message -like "*$match*"){ return }; throw }
    throw "Expected SQL rejection $match"
}
try {
    Invoke-LevelSql "CREATE DATABASE [$db]"
    $conn.ChangeDatabase($db)
    Invoke-LevelSql "ALTER DATABASE [$db] SET COMPATIBILITY_LEVEL=100"
    Invoke-LevelSql @"
CREATE TABLE _RefLevel(Lvl int, Exp_C bigint, Exp_M int);
DECLARE @i int=1;
WHILE @i<=120 BEGIN INSERT _RefLevel VALUES(@i,4000000000+@i,@i); SET @i+=1; END
CREATE TABLE _Char(CharID int PRIMARY KEY,CharName16 varchar(64) NOT NULL,CurLevel tinyint,MaxLevel tinyint,Deleted tinyint);
CREATE TABLE _CharSkillMastery([Level] int);
CREATE TABLE _CharCOS(Lvl int);
CREATE TABLE _CharTrijob([Level] int);
CREATE TABLE _Guild(Lvl int);
CREATE TABLE _RefSkill(Service int,ReqLearn_SP int,ReqCommon_Mastery1 int,ReqCommon_Mastery2 int,ReqCommon_MasteryLevel1 int,ReqCommon_MasteryLevel2 int);
INSERT _RefSkill VALUES(1,1,0,2,0,105);
"@
    $setup=Get-Content FixReport/LevelLimits.sql -Raw
    foreach($pass in 1,2){
        foreach($batch in ($setup -split '(?m)^GO\s*$')){ if($batch.Trim()){Invoke-LevelSql $batch} }
    }
    Invoke-LevelSql "INSERT _Char VALUES (1,'CurrentOnly',100,10,0),(2,'Historical',50,100,1),(3,'Both',61,70,0),(4,'AtCap',60,60,0);
        DECLARE @id int=5; WHILE @id<=52 BEGIN INSERT _Char VALUES(@id,REPLICATE('x',64),61,61,0); SET @id+=1; END"
    & .\build\LevelLimits.exe $db
    if($LASTEXITCODE){throw 'VC8 / ODBC tests failed'}
    if((Invoke-LevelSql "select count(*) from _Char where CharID=1 and CurLevel=100 and MaxLevel=10") -ne 1){throw 'Character changed'}
    if((Invoke-LevelSql 'select count(*) from _Char') -ne 52){throw 'Unexpected character count'}
    Invoke-LevelSql 'delete _Char'
    $values='110,110,100,100,330,240,2,7,5,5,20,20,40,60,20,10,10,20,10,20,20,105'
    Assert-LevelFailure "exec _LevelLimits 2,0,$values" 'Stale profile'
    Assert-LevelFailure "exec _LevelLimits 2,1,110" 'Invalid level profile'
    Invoke-LevelSql 'insert _Char values(1,''Above'',111,111,0)'
    Assert-LevelFailure "exec _LevelLimits 2,1,$values" 'Review characters'
    Invoke-LevelSql 'delete _Char; update _RefLevel set Exp_C=0 where Lvl=4'
    Assert-LevelFailure "exec _LevelLimits 2,1,$values" 'invalid level reference'
    Invoke-LevelSql 'update _RefLevel set Exp_C=4000000004 where Lvl=4'
    Invoke-LevelSql "create trigger RejectTest on _LevelLimitsHistory after insert as begin throw 51008,'Simulated failure',1; end"
    Assert-LevelFailure "exec _LevelLimits 2,1,$values" 'Simulated failure'
    if((Invoke-LevelSql 'select count(*) from _LevelLimitsHistory') -ne 2){throw 'History rollback failed'}
    Invoke-LevelSql 'drop trigger RejectTest'
    if((Invoke-LevelSql "exec _LevelLimits 2,1,$values") -ne 2){throw 'Save failed'}
    Invoke-LevelSql 'CREATE USER NoLevelAccess WITHOUT LOGIN'
    try {
        Invoke-LevelSql "EXECUTE AS USER='NoLevelAccess'"
        Assert-LevelFailure 'exec dbo._LevelLimits 0' '229|denied|reddedildi'
    } finally { Invoke-LevelSql 'REVERT' }
    Invoke-LevelSql "INSERT _Char VALUES(7,'ReadOnly',100,10,0)"
    Invoke-LevelSql 'GRANT EXECUTE ON dbo._LevelLimits TO NoLevelAccess'
    try {
        Invoke-LevelSql "EXECUTE AS USER='NoLevelAccess'"
        if((Invoke-LevelSql 'exec dbo._LevelLimits 0') -ne 2){throw 'EXECUTE access failed'}
        if((Invoke-LevelSql 'exec dbo._LevelLimits @Mode=4,@Expected=2,@Player=60') -ne 7){throw 'Blocker read failed'}
        Assert-LevelFailure 'select * from dbo._Char' '229|denied|reddedildi'
        Assert-LevelFailure 'update dbo._LevelLimitsHistory set [Player]=100 where Revision=2' '229|denied|reddedildi'
    } finally { Invoke-LevelSql 'REVERT' }
    $second=[System.Data.SqlClient.SqlConnection]::new($conn.ConnectionString)
    $second.Open()
    try {
        $second.ChangeDatabase($db)
        $other=$second.CreateCommand()
        $other.CommandText="exec _LevelLimits 2,2,"+$values.Replace('100,100','99,100')
        Invoke-LevelSql 'BEGIN TRANSACTION'
        try {
            $next=$values.Replace('100,100','98,100')
            if((Invoke-LevelSql "exec _LevelLimits 2,2,$next") -ne 3){throw 'First operator failed'}
            $task=$other.ExecuteScalarAsync()
            Start-Sleep -Milliseconds 180
            if($task.IsCompleted){throw 'Second operator did not wait for commit'}
            Invoke-LevelSql 'COMMIT'
        } finally { Invoke-LevelSql 'IF @@TRANCOUNT>0 ROLLBACK' }
        try { $task.GetAwaiter().GetResult(); throw 'Second operator overwrote the first' }
        catch { if($_.Exception.Message -notlike '*Stale profile*'){throw} }
        if((Invoke-LevelSql 'select [Skill] from dbo._LevelLimitsHistory where Revision=3') -ne 98){throw 'Winner mismatch'}
    } finally { $second.Dispose() }
    Write-Output 'PASS two concurrent SQL sessions, EXECUTE-only, direct write denied'
    Write-Output 'PASS LocalDB double installation, stale, partial, over-cap, invalid reference, insert rollback, retry'
} finally {
    $conn.ChangeDatabase('master')
    Invoke-LevelSql "IF DB_ID('$db') IS NOT NULL DROP DATABASE [$db]"
    $conn.Dispose()
}
