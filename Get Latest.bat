@echo off
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0sync\sync.ps1" get & exit /b
