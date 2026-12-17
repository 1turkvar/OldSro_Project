-- Salt okunur envanter. SRO_VT_SHARD üzerinde çalıştırılır.
USE [SRO_VT_SHARD];
SET NOCOUNT ON;
SET LOCK_TIMEOUT 4000;
SELECT MIN(Lvl) MinLvl,MAX(Lvl) MaxLvl,COUNT(DISTINCT Lvl) UniqueLvls,COUNT(*) TotalRows,
SUM(CASE WHEN Exp_C>0 THEN 1 ELSE 0 END) PositiveExp,MAX(Exp_M) MaxExpM,MAX(Cost_M) MaxCostM,MAX(Cost_ST) MaxCostST FROM dbo._RefLevel;
SELECT Lvl,Exp_C,Exp_M,Cost_M,Cost_ST,JobExp_Trader,JobExp_Hunter,JobExp_Robber FROM dbo._RefLevel WHERE Lvl IN(1,7,8,99,100,109,110,111,119,120,121,139,140) ORDER BY Lvl;
SELECT COUNT(*) AS ActiveRows, MAX(Basic_Level) MaxRank,MAX(ReqCommon_MasteryLevel1) MaxM1,MAX(ReqCommon_MasteryLevel2) MaxM2, SUM(CASE WHEN ReqCommon_MasteryLevel1>110 OR ReqCommon_MasteryLevel2>110 THEN 1 ELSE 0 END) Above110, COUNT(DISTINCT CASE WHEN ReqCommon_MasteryLevel1>110 OR ReqCommon_MasteryLevel2>110 THEN GroupID END) GroupsAbove110 FROM dbo._RefSkill WHERE Service=1 AND ReqLearn_SP>0;
SELECT MAX(CurLevel) CurMax,MAX(MaxLevel) HistMax, SUM(CASE WHEN CurLevel>MaxLevel THEN 1 ELSE 0 END) CurAboveHist, SUM(CASE WHEN CurLevel>110 THEN 1 ELSE 0 END) CurAbove110 FROM dbo._Char;
SELECT MAX([Level]) MasteryMax FROM dbo._CharSkillMastery;
SELECT MAX(total) MaxMasterySum FROM (SELECT SUM(CONVERT(int,[Level])) total FROM dbo._CharSkillMastery GROUP BY CharID) S;
SELECT MAX(Lvl) CosMax FROM dbo._CharCOS;
SELECT MAX([Level]) JobMax FROM dbo._CharTrijob;
SELECT MAX(Lvl) GuildMax FROM dbo._Guild;
SELECT CodeName128,[Type] FROM dbo._RefShardContentConfig WHERE Service=1 ORDER BY ID;
-- Örnek öneri. Yalnızca etkilenebilecek kayıtları sayar.
DECLARE @PlayerCap int=110, @MasteryCap int=110, @SkillCap int=110, @PetCap int=110;
SELECT COUNT(*) AS CharactersOverProposedCap FROM dbo._Char WHERE CurLevel>@PlayerCap;
SELECT COUNT(*) AS MasteryRowsOverProposedCap FROM dbo._CharSkillMastery WHERE [Level]>@MasteryCap;
SELECT COUNT(*) AS CosRowsOverProposedCap FROM dbo._CharCOS WHERE Lvl>@PetCap;
SELECT COUNT(*) AS SkillRowsOverProposedCap FROM dbo._RefSkill
WHERE Service=1 AND ReqLearn_SP>0 AND
((ReqCommon_Mastery1<>0 AND ReqCommon_MasteryLevel1>@SkillCap)
 OR (ReqCommon_Mastery2<>0 AND ReqCommon_MasteryLevel2>@SkillCap));
