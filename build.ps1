if (-not (Get-Command docker -ErrorAction SilentlyContinue)) { throw "Docker isn't installed. Get Docker Desktop first." }
docker run --rm -v "${PSScriptRoot}:/repo" -v k5macro-qmk:/qmk ghcr.io/qmk/qmk_cli:latest bash /repo/build.sh @args
if ($LASTEXITCODE -ne 0) { throw "Build failed. Is Docker Desktop running?" }
Write-Host "Firmware is in $PSScriptRoot\out"
