@echo off
setlocal
where cl >nul 2>nul
if errorlevel 1 (
  echo MSVC compiler not found. Run this from a Visual Studio Developer Command Prompt.
  pause
  exit /b 1
)
cl /nologo /std:c++17 /EHsc /DUNICODE /D_UNICODE main.cpp user32.lib gdi32.lib shell32.lib /link /SUBSYSTEM:WINDOWS /OUT:APEX_XAVIER_FF_PANEL.exe
if errorlevel 1 (
  echo Build failed.
  pause
  exit /b 1
)
echo Built APEX_XAVIER_FF_PANEL.exe
pause
