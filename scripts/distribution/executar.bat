@echo off
setlocal

cd /d "%~dp0"
chcp 65001 >nul

if "%~1"=="" (
    hurtip.exe hello.hurtip
) else (
    hurtip.exe "%~1"
)

set "RESULT=%ERRORLEVEL%"

echo.
pause

exit /b %RESULT%