@echo off
chcp 65001 >nul
cd /d "%~dp0"
echo ============================================
echo   SysTraceMon - 系统性能历史监控
echo   面板: http://127.0.0.1:26616
echo ============================================
echo.
if not exist "%~dp0logs" mkdir "%~dp0logs"
echo Starting SysTraceMon, log -> logs\performance-monitor.log
"%~dp0SysTraceMon.exe" --config "%~dp0config.json" --foreground >> "%~dp0logs\performance-monitor.log" 2>&1
echo SysTraceMon stopped.
pause
