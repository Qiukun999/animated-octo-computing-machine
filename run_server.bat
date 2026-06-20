@echo off
chcp 65001 >nul
cd /d "%~dp0bin"
pdp_server.exe
pause
