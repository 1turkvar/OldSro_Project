-- Optional test mapping. Only install in a test shard.
SET XACT_ABORT ON;
BEGIN TRANSACTION;
IF NOT EXISTS (SELECT 1 FROM dbo._GoriReward WITH (UPDLOCK,HOLDLOCK) WHERE CouponID=24857)
 INSERT dbo._GoriReward(CouponID,Position,RewardID,Enabled)
 VALUES(24857,1,5772,1),(24857,2,5808,1),(24857,3,5844,1);
IF (SELECT COUNT(*) FROM dbo._GoriChoices WHERE CouponID=24857 AND RewardID IN (5772,5808,5844))<>3
 THROW 51005,'Check existing ROC mapping and shard references',1;
COMMIT TRANSACTION;
