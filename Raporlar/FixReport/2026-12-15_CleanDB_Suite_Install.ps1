param([switch]$Install,[switch]$Restore)
$ErrorActionPreference='Stop'
if($Install -and $Restore){throw 'Select one mode'}
$root=Split-Path $PSScriptRoot -Parent
$dir=Join-Path $root 'BinOut/Clean DB'
$backup=Join-Path $root 'build/CleanDB_Suite_20261215'
$names=@('1- Honor Fix.sql','2- Fortress Fix (All).sql','3- Fortress Fix.sql','4- SRO_VT_ACCOUNT.sql','5- SRO_VT_LOG.sql','6- SRO_VT_SHARD.sql')
$hashes=@('4E1335F958EA1A517172CF05E24DC0F207F5B68492D2DB453EC9E47033ACDC69','D9D6CBFFB8D99C482667E3960A73725DB2D5CC5072A10D372C04A4988AF56FA4','C31F0D8717F8B8C111753ADA25CA28B490264F24B499DCE754EFD26A3F66C3F3','7778AA80F8311371C65C93033032C23BF4FA89D274543F767028FFE425D3A7C8','668D764C51BAD1C724D7457A5B09339FC63DD56D36251B37B2570E5FACEE6146','A452A920B00585276D156847AB772B6DC6A63B55125A05A871A05255EAFF49C4')
function Get-CleanDBDigest([byte[]]$Data){
 $sha=[Security.Cryptography.SHA256]::Create()
 try {return [BitConverter]::ToString($sha.ComputeHash($Data)).Replace('-','')} finally {$sha.Dispose()}
}
$plans=@()
for($i=0;$i -lt 6;$i++){
 $path=Join-Path $dir $names[$i]
 $bak=Join-Path $backup ($names[$i]+'.original')
 $current=[IO.File]::ReadAllBytes($path)
 $original=if(Test-Path -LiteralPath $bak){[IO.File]::ReadAllBytes($bak)}else{$current}
 if((Get-CleanDBDigest $original) -ne $hashes[$i]){throw "Missing or changed original $path"}
 $step=$names[$i].Substring(0,1)
 $src=Join-Path $PSScriptRoot ("2026-12-15_CleanDB_Suite_"+$step+".sql")
 $patched=[Text.Encoding]::ASCII.GetBytes(([IO.File]::ReadAllText($src).TrimEnd() -replace '\r?\n',"`r`n")+"`r`n")
 $now=Get-CleanDBDigest $current
 if($now -ne $hashes[$i] -and $now -ne (Get-CleanDBDigest $patched)){throw "Unexpected local changes $path"}
 $plans+=[pscustomobject]@{Path=$path;Bak=$bak;Original=[byte[]]$original;Patch=$patched;Current=$current;Digest=$now}
}
if($Install -or $Restore){
 [void][IO.Directory]::CreateDirectory($backup)
 foreach($p in $plans){
  if(!(Test-Path -LiteralPath $p.Bak)){[IO.File]::WriteAllBytes($p.Bak,$p.Original)}
  if((Get-FileHash -LiteralPath $p.Bak).Hash -ne (Get-CleanDBDigest $p.Original)){throw 'Backup mismatch'}
 }
 $done=@()
 try {
  foreach($p in $plans){
   if((Get-FileHash -LiteralPath $p.Path).Hash -ne $p.Digest){throw 'Concurrent file change'}
   $bytes=if($Restore){$p.Original}else{$p.Patch}
   if((Get-CleanDBDigest $bytes) -ne $p.Digest){
    $done+=$p
    [IO.File]::WriteAllBytes($p.Path,$bytes)
   }
   if((Get-FileHash -LiteralPath $p.Path).Hash -ne (Get-CleanDBDigest $bytes)){throw 'Write mismatch'}
  }
 } catch {
  foreach($p in $done){[IO.File]::WriteAllBytes($p.Path,$p.Current)}
  throw
 }
}
foreach($p in $plans){
 $active=(Get-FileHash -LiteralPath $p.Path).Hash
 [pscustomobject]@{Script=[IO.Path]::GetFileName($p.Path);Guarded=($active -eq (Get-CleanDBDigest $p.Patch));SHA256=$active}
}
