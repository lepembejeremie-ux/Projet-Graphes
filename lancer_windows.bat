@echo off
cd /d "%~dp0"
set "PATH=%CD%\dll;%PATH%"
if exist "bin\Release\sokoban_base.exe" (
  "bin\Release\sokoban_base.exe" %*
) else if exist "bin\Debug\sokoban_base.exe" (
  "bin\Debug\sokoban_base.exe" %*
) else (
  echo Compilez d'abord Sokoban.cbp avec Code::Blocks.
  pause
)
