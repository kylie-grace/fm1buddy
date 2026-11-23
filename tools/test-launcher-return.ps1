. F:\ESP32Platform\src\esp32-platform\scripts\Enter-Project.ps1
$fmCompiler = & 'C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe' -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -find 'VC\Tools\MSVC\**\bin\Hostx64\x64\cl.exe' | Select-Object -First 1
if (-not $fmCompiler) { throw 'Existing MSVC compiler not found' }
$fmMsvc = (Get-Item -LiteralPath $fmCompiler).Directory.Parent.Parent.Parent.FullName
$fmSdk = 'C:\Program Files (x86)\Windows Kits\10'
$fmSdkVersion = Get-ChildItem -LiteralPath "$fmSdk\Include" -Directory | Where-Object { Test-Path -LiteralPath "$($_.FullName)\ucrt\assert.h" } | Sort-Object Name -Descending | Select-Object -First 1 -ExpandProperty Name
$fmOldInclude = $env:INCLUDE
$fmOldLib = $env:LIB
try {
    $env:INCLUDE = "$fmMsvc\include;$fmSdk\Include\$fmSdkVersion\ucrt;$fmSdk\Include\$fmSdkVersion\shared;$fmSdk\Include\$fmSdkVersion\um"
    $env:LIB = "$fmMsvc\lib\x64;$fmSdk\Lib\$fmSdkVersion\ucrt\x64;$fmSdk\Lib\$fmSdkVersion\um\x64"
    & F:\ESP32Platform\envs\backup\Scripts\python.exe "$PSScriptRoot\test-launcher-return.py" $fmCompiler
    if ($LASTEXITCODE -ne 0) { throw 'Launcher-return host checks failed' }
} finally { $env:INCLUDE = $fmOldInclude; $env:LIB = $fmOldLib }
