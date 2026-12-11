@echo off
title ESP32 FPV Cockpit Server (localhost:8080)
cd /d "%~dp0"
echo Starting local FPV Cockpit server at http://localhost:8080 ...
echo Keep this window open while driving! Close it when finished.
start "" "http://localhost:8080"
python -m http.server 8080
pause
