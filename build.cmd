@echo off
setlocal
rem Run from an x64 Native Tools Command Prompt for Visual Studio.
cd /d "%~dp0" || exit /b 1
rc /nologo BlackScreen.rc || exit /b 1
cl /nologo /W4 /O1 /GS- /Zl BlackScreen.c BlackScreen.res /link /entry:start /nodefaultlib /subsystem:windows /out:BlackScreen.exe user32.lib kernel32.lib gdi32.lib
exit /b %errorlevel%
