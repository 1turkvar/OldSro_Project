param([Parameter(Mandatory=$true)][string]$Data)
$ErrorActionPreference='Stop'
function Read-Table($name) {
    foreach($line in Get-Content -LiteralPath (Join-Path $Data "$name.txt")) {
        if($line.Trim()){ ,($line.Split([char]9)) }
    }
}
function Format-Label($code) {
    $label=($code -replace '^(TITLE|ACHIEVE)_(NORMAL_|UNIQUE_MOB_|MATCH_|REQ_)?','').Replace('_',' ')
    if($label -notmatch '^[a-zA-Z0-9 ]+$'){throw $label}
    (Get-Culture en-US).TextInfo.ToTitleCase($label.ToLowerInvariant())
}
$titles=@(Read-Table reftitle)
$ach=@(Read-Table refachievement)
$rules=@(Read-Table refachievementcondition)
$rewards=@{};foreach($r in Read-Table refachievementrewardtitle){$rewards[$r[0]]=$r[1]}
$mon=@{};foreach($r in Read-Table refachievementconditionmonster){$mon[$r[0]]=$r[1]}
$level=@{};foreach($r in Read-Table refachievementconditionlevel){$level[$r[0]]=$r[1]}
$item=@{};foreach($r in Read-Table refachievementconditionitem){$item[$r[0]]=$r[5]}
$magic=@{};foreach($r in Read-Table refmagicoptbytitle){$magic[$r[0]]=@($r[1],$r[2])}
if($titles.Count -ne 196 -or $rules.Count -ne 62 -or $ach.Count -ne 32){throw 'Unexpected Rigid version'}
$cpp=@('#pragma once','// Generated from Rigid textdata by tools/BuildTitleData.ps1.','namespace TitleData {',
'struct Title { int id,category,minutes,opt,value; const wchar_t* name; };','static const Title titles[]={')
$sql=@('SET XACT_ABORT ON; BEGIN TRAN;','DECLARE @titles table(ID int PRIMARY KEY, Minutes int, Opt int, Value int);','INSERT @titles VALUES')
$rows=foreach($r in $titles){
    $id=[int]$r[0];$cat=[int]$r[2];$minutes=[int]$r[5];$opt=0;$value=0
    if($magic[$r[0]]){$opt=[int]$magic[$r[0]][0];$value=[int]$magic[$r[0]][1]}
    $cpp+="{ $id,$cat,$minutes,$opt,$value,L""$(Format-Label $r[1])"" },"
    "($id,$minutes,$opt,$value)"
}
$sql+=($rows -join ",`n")
$sql+='; MERGE TA.Title AS d USING @titles AS s ON d.ID=s.ID WHEN MATCHED THEN UPDATE SET Minutes=s.Minutes,Opt=s.Opt,Value=s.Value WHEN NOT MATCHED THEN INSERT VALUES(s.ID,s.Minutes,s.Opt,s.Value);'
$cpp+='};','struct Achievement { int id,category,level,reward; const wchar_t* name; };','static const Achievement achievements[]={'
$sql+='DECLARE @ach table(ID int PRIMARY KEY, UnlockLevel int, Reward int, Starts date, Ends date);','INSERT @ach VALUES'
$rows=foreach($r in $ach){
    $id=[int]$r[0];$cat=[int]$r[3];$unlock=[int]$r[2];$reward=[int]$rewards[$r[0]]
    $cpp+="{ $id,$cat,$unlock,$reward,L""$(Format-Label $r[1])"" },"
    "($id,$unlock,NULLIF($reward,0),'$(([datetime]$r[5]).ToString('yyyyMMdd'))','$(([datetime]$r[6]).ToString('yyyyMMdd'))')"
}
$sql+=($rows -join ",`n")
$sql+='; MERGE TA.Achievement AS d USING @ach AS s ON d.ID=s.ID WHEN MATCHED THEN UPDATE SET UnlockLevel=s.UnlockLevel,Reward=s.Reward,Starts=s.Starts,Ends=s.Ends WHEN NOT MATCHED THEN INSERT VALUES(s.ID,s.UnlockLevel,s.Reward,s.Starts,s.Ends);'
$cpp+='};','struct Rule { int id,achievement,goal,type,target; };','static const Rule rules[]={'
$sql+='DECLARE @rules table(ID int PRIMARY KEY, Ach int, Goal bigint, Kind int, Target int);','INSERT @rules VALUES'
$rows=foreach($r in $rules){
    $id=[int]$r[0];$parent=[int]$r[1];$goal=[int]$r[2];$kind=[int]$r[3];$target=0
    if($kind -eq 10){$target=[int]$mon[$r[0]]}
    if($kind -eq 8){$target=[int]$level[$r[0]]}
    if($kind -eq 6){$target=[int]$item[$r[0]]}
    if($kind -in 6,8,10 -and !$target){throw "Missing target $id"}
    $cpp+="{ $id,$parent,$goal,$kind,$target },"
    "($id,$parent,$goal,$kind,$target)"
}
$sql+=($rows -join ",`n")
$sql+=@"
; UPDATE s SET Target=ISNULL(l.ID,-1) FROM @rules s
JOIN SILKROAD_R_SHARD.dbo._RefObjCommon r ON r.ID=s.Target
LEFT JOIN dbo._RefObjCommon l ON l.CodeName128=r.CodeName128 COLLATE DATABASE_DEFAULT
WHERE s.Kind=10;
MERGE TA.ConditionDef AS d USING @rules AS s ON d.ID=s.ID
WHEN MATCHED THEN UPDATE SET Ach=s.Ach,Goal=s.Goal,Kind=s.Kind,Target=s.Target
WHEN NOT MATCHED THEN INSERT VALUES(s.ID,s.Ach,s.Goal,s.Kind,s.Target);
COMMIT;
GO
"@
$cpp+='};','}'
$cpp|Set-Content "$PSScriptRoot/../SilkroadOnline/TitleData.h" -Encoding ascii
$sql|Set-Content "$PSScriptRoot/TitleData.sql" -Encoding ascii
