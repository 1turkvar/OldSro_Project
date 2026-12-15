param([switch]$Install,[switch]$Restore)
$ErrorActionPreference='Stop'
if($Install -and $Restore){throw 'Select one mode'}
$root=Split-Path $PSScriptRoot -Parent
$dir=Join-Path $root 'BinOut/Clean DB'
$backup=Join-Path $root 'build/CleanDB_20261215'
$names=@('1- Honor Fix.sql','4- SRO_VT_ACCOUNT.sql','5- SRO_VT_LOG.sql')
$hashes=@('6C38043753616B226F0A13AD7929F8E12FA50D340F218ACA55B17A556BB2C0FE','ECCD9086E8524E239FFE52C6AE0887BBCEE6A95EF2E40BE10E1F3816C798F18D','8DF3A850A87330ABC58959660F2041DB7DE8E4EABE00A89F197C0F4CA6990212')
function Get-CleanDBDigest([byte[]]$Data){
 $sha=[Security.Cryptography.SHA256]::Create()
 try {return [BitConverter]::ToString($sha.ComputeHash($Data)).Replace('-','')} finally {$sha.Dispose()}
}
$plans=@()
for($i=0;$i -lt 3;$i++){
 $path=Join-Path $dir $names[$i]
 $bak=Join-Path $backup ($names[$i]+'.original')
 $current=[IO.File]::ReadAllBytes($path)
 $original=if(Test-Path -LiteralPath $bak){[IO.File]::ReadAllBytes($bak)}else{$current}
 if((Get-CleanDBDigest $original) -ne $hashes[$i]){throw "Missing or changed original $path"}
 $step=$names[$i].Substring(0,1)
 $patched=[IO.File]::ReadAllBytes((Join-Path $PSScriptRoot ("2026-12-15_CleanDB_"+$step+".sql")))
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
