param([switch]$Apply, [string]$Instance='.')
$ErrorActionPreference='Stop'
$db = New-Object System.Data.SqlClient.SqlConnection
$cfg = New-Object System.Data.SqlClient.SqlConnectionStringBuilder
$cfg['Data Source']=$Instance
$cfg['Initial Catalog']='SRO_VT_SHARD'
$cfg['Integrated Security']=$true
$cfg['Connect Timeout']=5
$db.ConnectionString=$cfg.ConnectionString
$db.Open()
$tx=$null
function Invoke-LocalSql([string]$sql) {
    $cmd=$db.CreateCommand()
    try {
        $cmd.Transaction=$tx
        $cmd.CommandText=$sql
        $cmd.CommandTimeout=30
        $cmd.ExecuteScalar()
    } finally { $cmd.Dispose() }
}
function Replace-Once($value,$pattern,$replacement) {
    $regex=[regex]::new($pattern,'IgnoreCase')
    if ($regex.Matches($value).Count -ne 1) {throw "Unexpected procedure: $pattern"}
    $regex.Replace($value,[string]$replacement)
}
$definitions=@{}
$original=@{}
$settings=@{}
$schema='osro_test_'+[guid]::NewGuid().ToString('N')
$targets=[ordered]@{
    _ClearCOSInvItems='SRO_VT_SHARD'
    _DeleteGPHistory='SRO_VT_SHARD'
    _RegisterPunishment='SRO_VT_ACCOUNT'
    _UpdatePunishment='SRO_VT_ACCOUNT'
    _SMC_EDIT_TRIJOB='SRO_VT_SHARD'
}
try {
    foreach($name in $targets.Keys) {
        $catalog=$targets[$name]
        $source=Invoke-LocalSql "USE [$catalog]; SELECT OBJECT_DEFINITION(OBJECT_ID('dbo.$name','P'))"
        if(!$source -or $source -is [DBNull]){throw "Missing $name"}
        $original[$name]=$source
        $settings[$name]=Invoke-LocalSql "SELECT 'SET ANSI_NULLS '+CASE uses_ansi_nulls WHEN 1 THEN 'ON' ELSE 'OFF' END+'; SET QUOTED_IDENTIFIER '+CASE uses_quoted_identifier WHEN 1 THEN 'ON' ELSE 'OFF' END+';' FROM sys.sql_modules WHERE object_id=OBJECT_ID('dbo.$name')"
        $body=Replace-Once $source "(?s)^.*?\b(?:CREATE|ALTER)\s+PROC(?:EDURE)?\s+\[?dbo\]?\.\[?$name\]?" "ALTER PROCEDURE [dbo].[$name]"
        if($body -notmatch 'OldSro-2124') {
            $body=Replace-Once $body '(?m)^\s*AS\s*$' "AS`r`n    -- OldSro-2124`r`n    SET NOCOUNT ON;`r`n"
            switch ($name) {
                _ClearCOSInvItems {
                    if($body -notmatch 'UPDATE\s+_ItemPool'){throw 'Unexpected COS cleanup'}
                }
                _DeleteGPHistory {
                    $body=Replace-Once $body '(?s)DECLARE\s+@DeleteLimitSize\s+TINYINT.*$' @'
    IF NOT EXISTS (SELECT 1 FROM dbo._GPHistory WHERE GuildID=@GuildID) RETURN -2;
    DECLARE @removed int;
    BEGIN TRY
        -- The reader orders newest first by ID. Delete only older rows of this guild.
        ;WITH ranked AS (
            SELECT ID, ROW_NUMBER() OVER (ORDER BY ID DESC) AS rn
            FROM dbo._GPHistory WHERE GuildID=@GuildID
        )
        DELETE FROM ranked WHERE rn > 100;
        SET @removed=@@ROWCOUNT;
        RETURN @removed;
    END TRY
    BEGIN CATCH
        RETURN -3;
    END CATCH
'@
                }
                _SMC_EDIT_TRIJOB {
                    $body=Replace-Once $body 'SELECT\s+CharID\s+FROM\s+_Char\s+WITH\s*\(NOLOCK\)' 'SELECT @CharID = CharID FROM dbo._Char'
                }
                default {
                    if($body -notmatch 'from\s+TB_User\s+where\s+postcode\s*=\s*@UserJID'){throw "Unexpected account lookup: $name"}
                    $body=$body.Substring(0,$body.IndexOf('-- OldSro-2124'))
                    $mode=if($name -eq '_UpdatePunishment'){1}else{0}
                    if(!$mode){$body+="DECLARE @SerialNo int = NULL;`r`n"}
                    $body+=(Get-Content "$PSScriptRoot/Punishment.sql" -Raw).Replace('$(UpdateMode)',[string]$mode)
                }
            }
            foreach($table in '_Guild','_CharCOS','_ItemPool','_InvCOS','_RentItemInfo','_CharTrijob') {
                $body=$body -replace "(?<![.\w])$table\b","dbo.$table"
            }
            # Keep the target alias consistent with the UPDATE ... FROM join.
            $body=$body.Replace('UPDATE dbo._ItemPool SET','UPDATE pool SET')
        }
        $definitions[$name]=$body
    }
    $tx=$db.BeginTransaction()
    foreach($catalog in @('SRO_VT_SHARD','SRO_VT_ACCOUNT')) {
        Invoke-LocalSql "USE [$catalog]; SET ANSI_NULLS ON; SET QUOTED_IDENTIFIER ON;"
        Invoke-LocalSql "CREATE SCHEMA [$schema]"
        $fixture=(Get-Content "$PSScriptRoot/$catalog.sql" -Raw).Replace('$(Fixture)',"[$schema]")
        $parts=$fixture -split '(?m)^GO\s*$'
        Invoke-LocalSql $parts[0]
        foreach($name in $targets.Keys) {
            if($targets[$name] -ne $catalog){continue}
            $trial=$definitions[$name].Replace('ALTER PROCEDURE','CREATE PROCEDURE').Replace('[dbo].',"[$schema].").Replace('dbo.',"[$schema].")
            if($trial -match '(?i)\bdbo\b'){throw "Unisolated $name"}
            Invoke-LocalSql $settings[$name]
            Invoke-LocalSql $trial
        }
        foreach($part in $parts[1..($parts.Length-1)]) {
            if ($part.Trim()) {
                $result=Invoke-LocalSql $part
                if($part.Contains('partial write') -and $result -ne -2){throw 'Expected -2 for failed block insert'}
            }
        }
        Write-Output "PASS $catalog isolated fixtures"
    }
    $tx.Rollback()
    $tx=$null
    if($Apply) {
        $dir=New-Item -ItemType Directory -Path (Join-Path $PSScriptRoot "../../../build/backup-$schema")
        $tx=$db.BeginTransaction()
        foreach($name in $targets.Keys) {
            $catalog=$targets[$name]
            $current=Invoke-LocalSql "USE [$catalog]; SELECT OBJECT_DEFINITION(OBJECT_ID('dbo.$name','P'))"
            if($current -cne $original[$name]){throw "Concurrent change: $name"}
            if(($current -replace '^CREATE\s+PROCEDURE','ALTER PROCEDURE').Trim() -ceq $definitions[$name].Trim()){Write-Output "Already current $name";continue}
            $undo=Replace-Once $current '(?s)^.*?\b(?:CREATE|ALTER)\s+PROCEDURE\s+' 'ALTER PROCEDURE '
            Set-Content -Encoding Unicode -LiteralPath (Join-Path $dir.FullName "$name.sql") -Value "USE [$catalog];`r`n$($settings[$name])`r`nGO`r`n$undo`r`nGO"
            Invoke-LocalSql $settings[$name]
            Invoke-LocalSql $definitions[$name]
            $readback=Invoke-LocalSql "SELECT OBJECT_DEFINITION(OBJECT_ID('dbo.$name','P'))"
            $normalized=$readback -replace '^CREATE\s+PROCEDURE','ALTER PROCEDURE'
            if($normalized.Trim() -cne $definitions[$name].Trim()){
                $mismatch=Compare-Object ($definitions[$name] -split '\r?\n') ($normalized -split '\r?\n')|Select-Object -First 2
                throw "Definition mismatch: $name $($mismatch.InputObject)"
            }
        }
        $tx.Commit()
        $tx=$null
        Write-Output "Committed and verified. Backup $($dir.FullName)"
    }
} finally {
    if($tx -and $tx.Connection){$tx.Rollback()}
    $db.Dispose()
}
