$ErrorActionPreference='Stop'
$ddl=Get-Content (Join-Path $PSScriptRoot 'Install.sql') -Raw
$ddl=$ddl.Replace('dbo._OldSroDonateGP','#DonateGP').Replace('dbo._OldSroGuildDonation','#Donation').Replace('dbo._GuildMember','#Member').Replace('dbo._Guild','#Guild').Replace('dbo._Char','#Player').Replace('CREATE OR ALTER PROCEDURE','CREATE PROCEDURE')
$pre=@"
SET NOCOUNT ON;
CREATE TABLE #Guild(ID int, Lvl tinyint, GatheredSP int);
CREATE TABLE #Member(GuildID int, CharID int, GP_Donation int);
CREATE TABLE #Player(GuildID int, CharID int, RemainSkillPoint int);
INSERT #Guild VALUES(1,5,2147483637);
INSERT #Member VALUES(1,2,2147483642);
INSERT #Player VALUES(1,2,100);
GO
"@
$test=@"
DECLARE @r int,@k varchar(32)=REPLICATE('A',32),@b varchar(32)=REPLICATE('B',32);
EXEC @r=#DonateGP 1,2,6,2147483637,2147483642,100,@k,0;
IF @r<>0 THROW 51000,'member cap',1;
EXEC @r=#DonateGP 1,2,11,2147483637,0,100,@k,0;
IF @r<>0 THROW 51000,'guild cap',1;
EXEC @r=#DonateGP 1,2,1,2147483637,2147483641,100,@k,0;
IF @r<>0 OR (SELECT GatheredSP FROM #Guild)<>2147483637 THROW 51000,'second row rollback',1;
EXEC @r=#DonateGP 1,2,1,2147483637,2147483642,99,@k,0;
IF @r<>0 OR EXISTS(SELECT 1 FROM #Donation) OR (SELECT GP_Donation FROM #Member)<>2147483642 OR (SELECT GatheredSP FROM #Guild)<>2147483637 THROW 51000,'SP rollback',1;
EXEC @r=#DonateGP 1,2,5,2147483637,2147483642,100,@k,0;
IF @r<>1 THROW 51000,'valid donation',1;
EXEC @r=#DonateGP 1,2,5,2147483637,2147483642,100,@k,0;
IF @r<>2 THROW 51000,'repeat',1;
EXEC @r=#DonateGP 1,2,5,2147483642,2147483647,100,@k,1;
IF @r<>2 THROW 51000,'lost reply',1;
EXEC @r=#DonateGP 1,3,5,2147483642,2147483647,100,@k,1;
IF @r<>0 THROW 51000,'wrong player',1;
IF (SELECT RemainSkillPoint FROM #Player)<>95 OR (SELECT GP_Donation FROM #Member)<>2147483647 OR (SELECT GatheredSP FROM #Guild)<>2147483642 THROW 51000,'double charge',1;
UPDATE #Member SET GP_Donation=0;
EXEC @r=#DonateGP 1,2,1,2147483642,0,95,@b,1;
IF @r<>0 THROW 51000,'unknown request',1;
EXEC @r=#DonateGP 1,2,1,2147483642,0,95,@b,0;
IF @r<>0 THROW 51000,'late submit',1;
EXEC @r=#DonateGP 1,2,5,2147483642,0,2147483647,'',8;
IF @r<>1 OR (SELECT RemainSkillPoint FROM #Player)<>95 OR (SELECT GatheredSP FROM #Guild)<>2147483647 THROW 51000,'automatic GP',1;
PRINT 'PASS SQL: caps, two rollback paths, exact limit, duplicate, lost ACK, session mismatch, late submit, automatic GP';
GO
"@
@($pre,$ddl,$test) -join "`n" | sqlcmd -S . -E -C -d tempdb -b
if($LASTEXITCODE){throw 'Guild donation SQL test failed'}
