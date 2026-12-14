@echo off
rem Remove horizontal root motion (X/Y) from .tka animation clips so they play in place.
rem Usage: inplace_tka.bat <tka file or folder> [-Bone <index>] [-DryRun]
chcp 65001 >nul
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0inplace_tka.ps1" %*
if errorlevel 1 pause
