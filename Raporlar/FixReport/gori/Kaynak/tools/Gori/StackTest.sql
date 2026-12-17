:r tools/Gori/Fixture.sql
EXEC dbo._GoriStack 1,15,103,5889,11251,3,16,135;
IF (SELECT Data FROM dbo._Items WHERE ID64=103)<>2 THROW 51110,'Expected two coupons',1;
EXEC dbo._GoriStack 1,15,103,5889,11287,2,17,95;
EXEC dbo._GoriExchange 1,15,103,5889,11323,1,0,0,0,79,0,0,0,0,0,0,0,0,0,0,0,0,0;
IF (SELECT COUNT(*) FROM dbo._GoriPayment)<>3 OR (SELECT RemainGold FROM dbo._Char)<>1000
 OR (SELECT COUNT(*) FROM dbo._Items WHERE RefItemID IN (11251,11287,11323))<>3
 THROW 51111,'Stack delivery mismatch',1;
ROLLBACK TRANSACTION;
PRINT 'PASS 3 -> 2 -> 1 -> final equipment in place';
GO
:r tools/Gori/Fixture.sql
BEGIN TRY
 EXEC dbo._GoriStack 1,15,103,5889,11251,3,14,135;
 THROW 51112,'Unexpected success',1;
END TRY
BEGIN CATCH
 IF ERROR_NUMBER()<>51007 OR @@TRANCOUNT<>0 THROW;
 PRINT 'PASS occupied destination rollback';
END CATCH
GO
:r tools/Gori/Fixture.sql
BEGIN TRY
 EXEC dbo._GoriStack 1,15,103,5889,11251,2,16,135;
 THROW 51112,'Unexpected success',1;
END TRY
BEGIN CATCH
 IF ERROR_NUMBER()<>51008 OR @@TRANCOUNT<>0 THROW;
 PRINT 'PASS stale quantity rollback';
END CATCH
GO
:r tools/Gori/Fixture.sql
BEGIN TRY
 EXEC dbo._GoriStack 1,15,103,5889,11251,3,17,135;
 THROW 51112,'Unexpected success',1;
END TRY
BEGIN CATCH
 IF ERROR_NUMBER()<>51009 OR @@TRANCOUNT<>0 THROW;
 PRINT 'PASS allocation failure rollback';
END CATCH
GO
