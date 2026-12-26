@echo off
setlocal EnableExtensions DisableDelayedExpansion
cd /d "%~dp0" || exit /b 1
echo Balos Plugin Installer / Windows x64 / Build source
if /i "%VSCMD_ARG_TGT_ARCH%"=="x64" goto ready
set "FINDER=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%FINDER%" goto needsvs
set "VSPATH="
for /f "usebackq tokens=*" %%v in ('"%FINDER%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath') do set "VSPATH=%%v"
if not defined VSPATH goto needsvs
call "%VSPATH%\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64
if errorlevel 1 goto needsvs
:ready
cd /d "%~dp0" || goto failed
where cl.exe >nul 2>&1 || goto needsvs
where rc.exe >nul 2>&1 || goto needsvs
if not exist "build" mkdir "build"
rc.exe /nologo /fo build\Balos.res Balos.rc || goto failed
cl.exe /nologo /TC /std:c11 /utf-8 /W3 /O2 /MT /Fo:build\Balos.obj Balos.c build\Balos.res /link /SUBSYSTEM:WINDOWS /MACHINE:X64 /MANIFEST:NO /DYNAMICBASE /NXCOMPAT /OUT:build\BalosPluginInstaller.exe kernel32.lib user32.lib gdi32.lib shell32.lib comdlg32.lib advapi32.lib dwmapi.lib || goto failed
echo Build complete. Open build\BalosPluginInstaller.exe
pause
exit /b 0
:needsvs
echo Install Desktop development with C++ and Windows SDK in Visual Studio Installer.
:failed
echo Build failed. Check the first error message.
pause
exit /b 1
