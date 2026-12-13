:r tools/Gori/Fixture.sql
EXEC dbo._GoriExchange 1,13,101,71,107,0,300,7,12345678901,64,1,456,0,0,0,0,0,0,0,0,0,0,0;
IF NOT EXISTS(SELECT 1 FROM dbo._Items WHERE ID64=101 AND RefItemID=107 AND OptLevel=7 AND Variance=12345678901 AND Data=64 AND MagParamNum=1 AND MagParam1=456)
 THROW 51102,'Equipment mismatch',1;
EXEC dbo._GoriExchange 1,13,101,107,71,0,0,7,0,64,0,0,0,0,0,0,0,0,0,0,0,0,0;
EXEC dbo._GoriExchange 1,14,102,24857,5808,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0;
IF NOT EXISTS(SELECT 1 FROM dbo._Items WHERE ID64=102 AND RefItemID=5808 AND MagParamNum=0)
 OR (SELECT COUNT(*) FROM dbo._GoriPayment)<>3 OR (SELECT RemainGold FROM dbo._Char)<>700
 THROW 51103,'Coupon or gold mismatch',1;
PRINT 'PASS install twice, equipment, zero fee, coupon, gold and audit';
ROLLBACK TRANSACTION;
GO
:r tools/Gori/Fixture.sql

EXEC dbo._GoriExchange 1,14,102,24857,5808,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0;
BEGIN TRY
 EXEC dbo._GoriExchange 1,14,102,24857,5808,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0;
 THROW 51104,'Unexpected success',1;
END TRY
BEGIN CATCH
 IF ERROR_NUMBER()<>51004 OR @@TRANCOUNT<>0 THROW;
 PRINT 'PASS duplicate rollback';
END CATCH
GO

:r tools/Gori/Fixture.sql


BEGIN TRY
 EXEC dbo._GoriExchange 1,13,101,71,107,0,1001,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0;
 THROW 51104,'Unexpected success',1;
END TRY
BEGIN CATCH
 IF ERROR_NUMBER()<>51003 OR @@TRANCOUNT<>0 THROW;
 PRINT 'PASS balance rollback';
END CATCH
GO

:r tools/Gori/Fixture.sql
UPDATE dbo._GoriReward SET Enabled=0 WHERE RewardID=5808;

BEGIN TRY
 EXEC dbo._GoriExchange 1,14,102,24857,5808,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0;
 THROW 51104,'Unexpected success',1;
END TRY
BEGIN CATCH
 IF ERROR_NUMBER()<>51001 OR @@TRANCOUNT<>0 THROW;
 PRINT 'PASS disabled rollback';
END CATCH
GO

:r tools/Gori/Fixture.sql


BEGIN TRY
 EXEC dbo._GoriExchange 1,14,101,71,107,0,300,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0;
 THROW 51104,'Unexpected success',1;
END TRY
BEGIN CATCH
 IF ERROR_NUMBER()<>51004 OR @@TRANCOUNT<>0 THROW;
 PRINT 'PASS wrong slot rollback';
END CATCH
GO

:r tools/Gori/Fixture.sql


BEGIN TRY
 EXEC dbo._GoriExchange 1,14,102,24857,71,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0;
 THROW 51104,'Unexpected success',1;
END TRY
BEGIN CATCH
 IF ERROR_NUMBER()<>51001 OR @@TRANCOUNT<>0 THROW;
 PRINT 'PASS wrong target rollback';
END CATCH
GO
