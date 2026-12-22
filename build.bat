@echo off
setlocal
if exist "%~dp0local.bat" call "%~dp0local.bat"
if not defined MSVC71-ROOT-PATH (
    echo MSVC71-ROOT-PATH is not set. Write the path of msvc71-root into local.bat:
    echo set "MSVC71-ROOT-PATH=C:\path\to\msvc71-root"
    exit /b 1
)
if not defined DXSDK-PATH (
    echo DXSDK-PATH is not set. Write the path of dxsdk_oct2006 into local.bat:
    echo set "DXSDK-PATH=C:\path\to\dxsdk_oct2006"
    exit /b 1
)
set "VC=%MSVC71-ROOT-PATH%\Vc7"
set "INCLUDE=%VC%\include;%VC%\PlatformSDK\Include;%DXSDK-PATH%\Include"
set "LIB=%VC%\lib;%VC%\PlatformSDK\Lib"
set "PATH=%VC%\bin;%PATH%"
cd /d "%~dp0"
if not exist build mkdir build
cl /nologo /c /TP /MT /O2 /Gz /Gy /GF /Oi /DNDEBUG /GL /GS /EHsc /Isrc /Fobuild\ /Fdbuild\ src\core\main.cpp src\core\zunlib.cpp /Zi
if errorlevel 1 exit /b 1
link /nologo /ltcg /subsystem:windows /incremental:no /fixed /base:0x00400000 /opt:noref /opt:noicf /opt:nowin98 /out:build\th10.exe /map:build\th10.map build\main.obj build\zunlib.obj /debug /pdb:build\th10.pdb user32.lib
if errorlevel 1 exit /b 1
echo Built build\th10.exe.