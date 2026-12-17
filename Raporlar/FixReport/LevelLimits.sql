-- Run as database owner on the local shard. No public grants. SQL Server compatibility 100.
SET NOCOUNT ON;
SET XACT_ABORT ON;
IF DB_NAME() <> 'SRO_VT_SHARD' AND DB_NAME() NOT LIKE 'LevelLimitsTest[_]%'
    THROW 51000, 'Select SRO_VT_SHARD first', 1;
BEGIN TRANSACTION;
IF OBJECT_ID('dbo._LevelLimitsHistory','U') IS NULL
BEGIN
    CREATE TABLE dbo._LevelLimitsHistory(
        Shard sysname NOT NULL DEFAULT DB_NAME(),
        Revision int NOT NULL,
        SavedBy sysname NOT NULL DEFAULT ORIGINAL_LOGIN(),
        SavedUTC datetime2 NOT NULL DEFAULT SYSUTCDATETIME(),
        [Player] int NOT NULL,
        [Mastery] int NOT NULL,
        [Skill] int NOT NULL,
        [Pet] int NOT NULL,
        [China] int NOT NULL,
        [Europe] int NOT NULL,
        [Factor] int NOT NULL,
        [Job] int NOT NULL,
        [Guild] int NOT NULL,
        [Party] int NOT NULL,
        [CreateGuild] int NOT NULL,
        [JoinJob] int NOT NULL,
        [Graduate] int NOT NULL,
        [Mentor] int NOT NULL,
        [Pvp] int NOT NULL,
        [Death] int NOT NULL,
        [Revive] int NOT NULL,
        [Teleport] int NOT NULL,
        [Free] int NOT NULL,
        [Arena] int NOT NULL,
        [Flag] int NOT NULL,
        [Association] int NOT NULL,
        PRIMARY KEY(Shard,Revision));
    INSERT dbo._LevelLimitsHistory(Revision,[Player], [Mastery], [Skill], [Pet], [China], [Europe], [Factor], [Job], [Guild], [Party], [CreateGuild], [JoinJob], [Graduate], [Mentor], [Pvp], [Death], [Revive], [Teleport], [Free], [Arena], [Flag], [Association]) VALUES(0,110, 110, 110, 110, 330, 240, 2, 7, 5, 5, 20, 20, 40, 60, 20, 10, 10, 20, 10, 20, 20, 105);
END;
IF OBJECT_ID('dbo._LevelLimits','P') IS NULL EXEC('CREATE PROCEDURE dbo._LevelLimits AS RETURN 1');
COMMIT;
GO
-- 0 read latest, 1 preview, 2 append approved proposal, 3 validate saved snapshot for publication.
-- 4 read one page of characters blocking a proposed cap. No extra table grants.
ALTER PROCEDURE dbo._LevelLimits @Mode int, @Expected int=0,
    @Player int=NULL,
    @Mastery int=NULL,
    @Skill int=NULL,
    @Pet int=NULL,
    @China int=NULL,
    @Europe int=NULL,
    @Factor int=NULL,
    @Job int=NULL,
    @Guild int=NULL,
    @Party int=NULL,
    @CreateGuild int=NULL,
    @JoinJob int=NULL,
    @Graduate int=NULL,
    @Mentor int=NULL,
    @Pvp int=NULL,
    @Death int=NULL,
    @Revive int=NULL,
    @Teleport int=NULL,
    @Free int=NULL,
    @Arena int=NULL,
    @Flag int=NULL,
    @Association int=NULL,
    @Page int=0
AS
BEGIN
    SET NOCOUNT ON;
    SET XACT_ABORT ON;
    SET LOCK_TIMEOUT 4000;
    IF @Mode IS NULL OR @Mode NOT BETWEEN 0 AND 4 OR @Expected IS NULL
        THROW 51001, 'Invalid action', 1;
    BEGIN TRANSACTION;
    DECLARE @rev int, @same int=0;
    SELECT @rev=MAX(Revision) FROM dbo._LevelLimitsHistory WITH(UPDLOCK,HOLDLOCK) WHERE Shard=DB_NAME();
    IF @rev IS NULL OR (@Mode<>0 AND @rev<>@Expected)
        THROW 51002, 'Stale profile. Query again.', 1;
    IF @Mode=4
    BEGIN
        IF @Player IS NULL OR @Player NOT BETWEEN 1 AND 120 OR @Page IS NULL OR @Page NOT BETWEEN 0 AND 42949672
            THROW 51003, 'Invalid level cap or page', 1;
        DECLARE @offset bigint=CONVERT(bigint,@Page)*50;
        ;WITH Blockers AS
        (
            SELECT CharID, CharName16, CurLevel, MaxLevel, Deleted,
                   ROW_NUMBER() OVER(ORDER BY CharID) AS rn
            FROM dbo._Char
            WHERE CurLevel>@Player OR MaxLevel>@Player
        )
        SELECT CharID, CharName16, CurLevel, MaxLevel, Deleted
        FROM Blockers WHERE rn>@offset AND rn<=@offset+51 ORDER BY rn;
        COMMIT;
        RETURN;
    END;
    IF @Mode IN (0,3)
        SELECT @Player=[Player],
               @Mastery=[Mastery],
               @Skill=[Skill],
               @Pet=[Pet],
               @China=[China],
               @Europe=[Europe],
               @Factor=[Factor],
               @Job=[Job],
               @Guild=[Guild],
               @Party=[Party],
               @CreateGuild=[CreateGuild],
               @JoinJob=[JoinJob],
               @Graduate=[Graduate],
               @Mentor=[Mentor],
               @Pvp=[Pvp],
               @Death=[Death],
               @Revive=[Revive],
               @Teleport=[Teleport],
               @Free=[Free],
               @Arena=[Arena],
               @Flag=[Flag],
               @Association=[Association]
        FROM dbo._LevelLimitsHistory WHERE Shard=DB_NAME() AND Revision=@rev;
    IF @Player IS NULL OR @Player NOT BETWEEN 1 AND 120
       OR @Mastery IS NULL OR @Mastery NOT BETWEEN 1 AND 120
       OR @Skill IS NULL OR @Skill NOT BETWEEN 1 AND 120
       OR @Pet IS NULL OR @Pet NOT BETWEEN 1 AND 110
       OR @China IS NULL OR @China NOT BETWEEN 1 AND 360
       OR @Europe IS NULL OR @Europe NOT BETWEEN 1 AND 240
       OR @Factor IS NULL OR @Factor NOT BETWEEN 1 AND 3
       OR @Job IS NULL OR @Job NOT BETWEEN 1 AND 7
       OR @Guild IS NULL OR @Guild NOT BETWEEN 4 AND 5
       OR @Party IS NULL OR @Party NOT BETWEEN 1 AND 120
       OR @CreateGuild IS NULL OR @CreateGuild NOT BETWEEN 1 AND 120
       OR @JoinJob IS NULL OR @JoinJob NOT BETWEEN 20 AND 120
       OR @Graduate IS NULL OR @Graduate NOT BETWEEN 31 AND 119
       OR @Mentor IS NULL OR @Mentor NOT BETWEEN 32 AND 120
       OR @Pvp IS NULL OR @Pvp NOT BETWEEN 1 AND 120
       OR @Death IS NULL OR @Death NOT BETWEEN 1 AND 120
       OR @Revive IS NULL OR @Revive NOT BETWEEN 1 AND 120
       OR @Teleport IS NULL OR @Teleport NOT BETWEEN 1 AND 120
       OR @Free IS NULL OR @Free NOT BETWEEN 1 AND 120
       OR @Arena IS NULL OR @Arena NOT BETWEEN 20 AND 120
       OR @Flag IS NULL OR @Flag NOT BETWEEN 20 AND 120
       OR @Association IS NULL OR @Association NOT BETWEEN 1 AND 120
       OR @Skill>@Mastery OR @Mastery>@Player OR @Pet>@Player
       OR @Graduate>=@Mentor OR @Free>@Teleport
        THROW 51003, 'Invalid level profile', 1;
    IF EXISTS(SELECT 1 FROM dbo._LevelLimitsHistory WHERE Shard=DB_NAME() AND Revision=@rev
        AND [Player]=@Player AND [Mastery]=@Mastery AND [Skill]=@Skill AND [Pet]=@Pet AND [China]=@China AND [Europe]=@Europe AND [Factor]=@Factor AND [Job]=@Job AND [Guild]=@Guild AND [Party]=@Party AND [CreateGuild]=@CreateGuild AND [JoinJob]=@JoinJob AND [Graduate]=@Graduate AND [Mentor]=@Mentor AND [Pvp]=@Pvp AND [Death]=@Death AND [Revive]=@Revive AND [Teleport]=@Teleport AND [Free]=@Free AND [Arena]=@Arena AND [Flag]=@Flag AND [Association]=@Association) SET @same=1;
    DECLARE @chars int,@masteries int,@pets int,@skills int,@jobs int,@guilds int,@ref int=0,
            @i int=1,@exp bigint,@cost int;
    WHILE @i<=@Player
    BEGIN
        SELECT @exp=Exp_C,@cost=Exp_M FROM dbo._RefLevel WHERE Lvl=@i;
        IF @@ROWCOUNT<>1 OR @exp IS NULL OR @exp<=0 OR @cost IS NULL OR @cost<0
            THROW 51004, 'Missing or invalid level reference', 1;
        SET @ref=(CONVERT(bigint,@ref)*131+@exp%2147483647+@cost)%2147483647;
        SET @i=@i+1;
    END;
    SELECT @chars=COUNT(*) FROM dbo._Char WHERE CurLevel>@Player OR MaxLevel>@Player;
    SELECT @masteries=COUNT(*) FROM dbo._CharSkillMastery WHERE [Level]>@Mastery;
    SELECT @pets=COUNT(*) FROM dbo._CharCOS WHERE Lvl>@Pet;
    SELECT @skills=COUNT(*) FROM dbo._RefSkill WHERE Service=1 AND ReqLearn_SP>0 AND
        ((ReqCommon_Mastery1<>0 AND ReqCommon_MasteryLevel1>@Skill) OR
         (ReqCommon_Mastery2<>0 AND ReqCommon_MasteryLevel2>@Skill));
    SELECT @jobs=COUNT(*) FROM dbo._CharTrijob WHERE [Level]>@Job;
    SELECT @guilds=COUNT(*) FROM dbo._Guild WHERE Lvl>@Guild;
    IF @Mode IN (2,3) AND @chars>0
        THROW 51005, 'Review characters above cap before publishing', 1;
    IF @Mode=2 AND @same=0
    BEGIN
        SET @rev=@rev+1;
        INSERT dbo._LevelLimitsHistory(Revision,[Player], [Mastery], [Skill], [Pet], [China], [Europe], [Factor], [Job], [Guild], [Party], [CreateGuild], [JoinJob], [Graduate], [Mentor], [Pvp], [Death], [Revive], [Teleport], [Free], [Arena], [Flag], [Association])
        VALUES(@rev,@Player, @Mastery, @Skill, @Pet, @China, @Europe, @Factor, @Job, @Guild, @Party, @CreateGuild, @JoinJob, @Graduate, @Mentor, @Pvp, @Death, @Revive, @Teleport, @Free, @Arena, @Flag, @Association);
    END;
    COMMIT;
    SELECT @rev,@ref,@Player, @Mastery, @Skill, @Pet, @China, @Europe, @Factor, @Job, @Guild, @Party, @CreateGuild, @JoinJob, @Graduate, @Mentor, @Pvp, @Death, @Revive, @Teleport, @Free, @Arena, @Flag, @Association,@chars,@masteries,@pets,@skills,@jobs,@guilds;
END;
GO
