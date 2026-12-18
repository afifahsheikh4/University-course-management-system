@echo off
cd /d "%~dp0"
where node >nul 2>&1 || (echo Node.js 20 or later is required. & pause & exit /b)
node server.cjs --open
pause
