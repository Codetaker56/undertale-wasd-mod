@echo off
REM Build all three d3d9.dll variants + keymap self-check. Output -> out\<variant>\d3d9.dll
setlocal
set "PATH=C:\Program Files (x86)\Microsoft Visual Studio\Installer;%PATH%"
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars32.bat" >nul
if errorlevel 1 ( echo vcvars failed & exit /b 1 )
cd /d "%~dp0"

echo self-check...
cl /nologo /EHsc /O2 test.cpp /Fe:test.exe >nul || exit /b 1
.\test.exe || ( echo SELF-CHECK FAILED & exit /b 1 )

for %%V in (wasd nomin both) do (
    if not exist "out\%%V" mkdir "out\%%V"
)
echo building wasd...
cl /nologo /O2 /LD /DFEATURE_WASD d3d9proxy.cpp /Fe:out\wasd\d3d9.dll /link /DEF:d3d9.def user32.lib gdi32.lib >nul || exit /b 1
echo building nomin...
cl /nologo /O2 /LD /DFEATURE_NOMIN d3d9proxy.cpp /Fe:out\nomin\d3d9.dll /link /DEF:d3d9.def user32.lib gdi32.lib >nul || exit /b 1
echo building both...
cl /nologo /O2 /LD /DFEATURE_WASD /DFEATURE_NOMIN d3d9proxy.cpp /Fe:out\both\d3d9.dll /link /DEF:d3d9.def user32.lib gdi32.lib >nul || exit /b 1

del /q *.obj test.exe out\*\d3d9.exp out\*\d3d9.lib 2>nul
echo DONE. out\wasd\ out\nomin\ out\both\
endlocal
