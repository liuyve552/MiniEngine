@echo off
echo ========================================
echo MiniEngine - 2D Game Engine Demo
echo ========================================
echo.
echo Starting game...
echo.
cd /d "%~dp0build"
start MiniEngine.exe
echo.
echo Game window should open now!
echo Close this window or press any key to exit...
pause >nul
