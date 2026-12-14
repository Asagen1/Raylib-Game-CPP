# Downloads the raylib 5.5 mingw-w64 static build into vendor/raylib.
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$vendor = Join-Path $root 'vendor'
$target = Join-Path $vendor 'raylib'
$zip = Join-Path $vendor 'raylib.zip'

if (Test-Path (Join-Path $target 'lib\libraylib.a')) {
  Write-Host 'raylib already vendored.'
  exit 0
}

New-Item -ItemType Directory -Force -Path $vendor | Out-Null
Invoke-WebRequest -Uri 'https://github.com/raysan5/raylib/releases/download/5.5/raylib-5.5_win64_mingw-w64.zip' -OutFile $zip -UseBasicParsing
Expand-Archive -Path $zip -DestinationPath $vendor -Force
Move-Item (Join-Path $vendor 'raylib-5.5_win64_mingw-w64') $target
Remove-Item $zip
Write-Host 'raylib 5.5 ready.'
