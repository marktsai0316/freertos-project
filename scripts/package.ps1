
$ErrorActionPreference = "Stop"

$Root = Split-Path $PSScriptRoot -Parent
$Build = "$Root\build-simulator"
$Dist = "$Root\dist\firmware"

$MsysBin = "C:\msys64\ucrt64\bin"
$Objdump = "$MsysBin\objdump.exe"

# Create package directory
New-Item -ItemType Directory -Force $Dist | Out-Null

Copy-Item "$Build\firmware.exe" $Dist -Force

$Visited = @{}

function Copy-Dependencies {
    param([string]$File)

    $Name = Split-Path $File -Leaf

    if ($Visited.ContainsKey($Name)) {
        return
    }

    $Visited[$Name] = $true

    $Dependencies = & $Objdump -p $File |
        Select-String "DLL Name:\s*(.+)$"

    foreach ($Dependency in $Dependencies) {

        $Dll = $Dependency.Matches[0].Groups[1].Value.Trim()

        $Source = "$MsysBin\$Dll"

        if (Test-Path $Source) {

            Write-Host "[DLL] $Dll"

            Copy-Item $Source $Dist -Force

            Copy-Dependencies "$Dist\$Dll"

        } else {
            Write-Host "[External/System] $Dll"
        }
    }
}

Copy-Dependencies "$Dist\firmware.exe"

# Copy runtime resources if present
foreach ($Folder in @("assets", "config", "storage")) {

    if (Test-Path "$Root\$Folder") {
        Copy-Item "$Root\$Folder" $Dist -Recurse -Force
    }
}

# Create launcher
@'
@echo off
cd /d "%~dp0"
set "PATH=%~dp0;%SystemRoot%\System32\Npcap;%PATH%"
firmware.exe
pause
'@ | Set-Content "$Dist\run.bat" -Encoding ASCII

# Create ZIP package
Compress-Archive `
    -Path "$Dist\*" `
    -DestinationPath "$Root\dist\firmware-win64.zip" `
    -Force

Write-Host ""
Write-Host "Package completed:"
Write-Host "$Root\dist\firmware-win64.zip"
