IF DB_NAME()<>'SRO_VT_SHARD' THROW 51107,'Check shard name',1;
BEGIN TRANSACTION;
GO
:r tools/Gori/Install.sql
:r tools/Gori/Example.sql
GO
COMMIT TRANSACTION;
SELECT r.Position,r.RewardID,t.CodeName128 FROM dbo._GoriChoices r
JOIN dbo._RefObjCommon t ON r.RewardID=t.ID WHERE r.CouponID=24857 ORDER BY r.Position;
GO
