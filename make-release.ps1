# Builds Zuma Gamemodes and packages it for players:
#   dist\ZumaGamemodes-v<version>\      ZumaGamemodes.exe, bass.dll, README.txt, licenses
#   dist\ZumaGamemodes-v<version>.zip
# The version comes from source\CircleShoot\ModInfo.h (kModVersion).
# No game files are included: players use their own copy of Zuma Deluxe.
# bass.dll (BASS 2.4, free for non-commercial use) is included because the
# build uses the BASS 2.4 API and the game ships an older bass.dll. It is taken
# from TestGame\bass.dll.
#
# Usage: powershell -NoProfile -ExecutionPolicy Bypass -File make-release.ps1 [-NoBuild]
param([switch]$NoBuild)

$ErrorActionPreference = "Stop"
Set-Location $PSScriptRoot

$modInfo = Get-Content "source\CircleShoot\ModInfo.h" -Raw
if ($modInfo -notmatch 'kModVersion\s*=\s*"([^"]+)"') {
    throw "Could not read kModVersion from ModInfo.h"
}
$version = $Matches[1]
Write-Host "Zuma Gamemodes v$version"

if (-not $NoBuild) {
    & powershell.exe -NoProfile -ExecutionPolicy Bypass -File "$PSScriptRoot\build-vs2002.ps1"
    if ($LASTEXITCODE -ne 0) { throw "Build failed" }
}

$exe = "build\source\CircleShoot\Zuma.exe"
if (-not (Test-Path $exe)) { throw "Missing $exe - build first" }

$name = "ZumaGamemodes-v$version"
$dist = Join-Path $PSScriptRoot "dist"
$out = Join-Path $dist $name
$zip = Join-Path $dist "$name.zip"

if (Test-Path $out) { Remove-Item -Recurse -Force $out }
if (Test-Path $zip) { Remove-Item -Force $zip }
New-Item -ItemType Directory -Force $out | Out-Null

Copy-Item $exe (Join-Path $out "ZumaGamemodes.exe")

$bass = "TestGame\bass.dll"
if (-not (Test-Path $bass)) { throw "Missing $bass (BASS 2.4 from https://www.un4seen.com/)" }
$bassVersion = (Get-Item $bass).VersionInfo.FileVersion
if ($bassVersion -notlike "2.4*") { throw "$bass is version $bassVersion; the build needs BASS 2.4" }
Copy-Item $bass (Join-Path $out "bass.dll")
Copy-Item "PopCap Framework License.txt" $out
Copy-Item "Other Licenses.txt" $out

# Player readme with the version filled in (CRLF so Notepad shows it right).
$readme = (Get-Content "release\README.txt" -Raw) -replace '\{VERSION\}', $version
$readme = $readme -replace "`r?`n", "`r`n"
[System.IO.File]::WriteAllText((Join-Path $out "README.txt"), $readme)

Compress-Archive -Path (Join-Path $out "*") -DestinationPath $zip
Write-Host "Done: $zip"
