param(
    [string]$Bin = (Join-Path $PSScriptRoot "out\keychron_k5_version_2_ansi_rgb_k5macro.bin"),
    [string]$Tool = "$env:LOCALAPPDATA\QMK\Toolbox\wb32-dfu-updater_cli.exe"
)
if (-not (Test-Path $Tool)) { throw "Can't find $Tool. Install QMK Toolbox and open it once." }
if (-not (Test-Path $Bin)) { throw "Can't find $Bin. Run build.ps1 or pass -Bin." }

Write-Host "Waiting for the keyboard. Press Fn+Esc, or on other firmware unplug it, hold Esc and plug it back in."
Write-Host "Don't unplug it once it starts writing."
$ErrorActionPreference = "Continue"
& $Tool -t -w -s 0x08000000 -D $Bin 2>&1 | ForEach-Object { "$_" }
if ($LASTEXITCODE -ne 0) { throw "Flash failed (exit $LASTEXITCODE). See docs/flashing.md to recover." }
Write-Host "Done. Unplug the keyboard and plug it back in."
