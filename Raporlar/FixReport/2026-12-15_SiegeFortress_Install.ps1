param([switch]$Install,[switch]$Restore)
$ErrorActionPreference='Stop'
if($Install -and $Restore){throw 'Select one mode'}
$root=Split-Path $PSScriptRoot -Parent
$dir=Join-Path $root 'BinOut/Clean DB'
$backup=Join-Path $root 'build/FortressFix_20261215'
$names=@('2- Fortress Fix (All).sql','3- Fortress Fix.sql','6- SRO_VT_SHARD.sql')
$hashes=@('0AB250CB8091FF8324F9004DE5FC9FC6445454E7FBBF72181B2205976773EAC7','A56EC9638BD6BF13A8C817F076C9B1FC8C7B447719CAC810A5961743AD1262B8','CF813CB7289E1210390740667BA76607D24F0501F2F90815306819E3755BC7F3')
function Get-FortressDigest([byte[]]$Data){
 $sha=[Security.Cryptography.SHA256]::Create()
 try {return [BitConverter]::ToString($sha.ComputeHash($Data)).Replace('-','')} finally {$sha.Dispose()}
}
$plans=@()
for($i=0;$i -lt 3;$i++){
 $path=Join-Path $dir $names[$i]
 $bak=Join-Path $backup ($names[$i]+'.original')
 $current=[IO.File]::ReadAllBytes($path)
 $original=if(Test-Path -LiteralPath $bak){[IO.File]::ReadAllBytes($bak)}else{$current}
 if((Get-FortressDigest $original) -ne $hashes[$i]){throw "Missing or changed original $path"}
 if($i -eq 0){
  $patched=[IO.File]::ReadAllBytes((Join-Path $PSScriptRoot '2026-12-15_SiegeFortress.sql'))
 }else{
  $encoding=[Text.Encoding]::GetEncoding(28591)
  $text=$encoding.GetString($original)
  $body=$text -replace '(?is)^\s*USE\s+\[SRO_VT_SHARD\]\s+GO\s+',''
  if($body -eq $text -or $body -match '(?im)^\s*GO\b'){throw "Unexpected batch $path"}
  $token=if($i -eq 1){'RESET_FORTRESS'}else{'RESET_ENTIRE_SHARD'}
  $patch=@"
-- OldSro guarded reset. Requires an explicit one-time session token.
USE [SRO_VT_SHARD];
IF @@TRANCOUNT<>0 THROW 55100,'Run in a separate session.',1;
IF ISNULL(CONVERT(nvarchar(128),SESSION_CONTEXT(N'OldSroReset')),N'')<>N'$token'
 THROW 55101,'Destructive reset blocked. See the SiegeFortress FixReport.',1;
EXEC sys.sp_set_session_context @key=N'OldSroReset',@value=NULL;
SET XACT_ABORT ON;
BEGIN TRY
 BEGIN TRAN;
$body
 COMMIT TRAN;
END TRY
BEGIN CATCH
 IF XACT_STATE()<>0 ROLLBACK TRAN;
 THROW;
END CATCH;
"@
  $patched=$encoding.GetBytes($patch)
 }
 $now=Get-FortressDigest $current
 if($now -ne $hashes[$i] -and $now -ne (Get-FortressDigest $patched)){throw "Unexpected local changes $path"}
 $plans+=[pscustomobject]@{Path=$path;Bak=$bak;Original=[byte[]]$original;Patch=$patched;Current=$current;Digest=$now}
}
if($Install -or $Restore){
 [void][IO.Directory]::CreateDirectory($backup)
 foreach($p in $plans){
  if(!(Test-Path -LiteralPath $p.Bak)){[IO.File]::WriteAllBytes($p.Bak,$p.Original)}
  if((Get-FileHash -LiteralPath $p.Bak).Hash -ne (Get-FortressDigest $p.Original)){throw 'Backup mismatch'}
 }
 $done=@()
 try {
  foreach($p in $plans){
   if((Get-FileHash -LiteralPath $p.Path).Hash -ne $p.Digest){throw 'Concurrent file change'}
   $bytes=if($Restore){$p.Original}else{$p.Patch}
   if((Get-FortressDigest $bytes) -ne $p.Digest){
    $done+=$p
    [IO.File]::WriteAllBytes($p.Path,$bytes)
   }
   if((Get-FileHash -LiteralPath $p.Path).Hash -ne (Get-FortressDigest $bytes)){throw 'Write mismatch'}
  }
 } catch {
  foreach($p in $done){[IO.File]::WriteAllBytes($p.Path,$p.Current)}
  throw
 }
}
foreach($p in $plans){
 $active=(Get-FileHash -LiteralPath $p.Path).Hash
 [pscustomobject]@{Script=[IO.Path]::GetFileName($p.Path);Guarded=($active -eq (Get-FortressDigest $p.Patch));SHA256=$active}
}
