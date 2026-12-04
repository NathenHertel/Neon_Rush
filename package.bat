@echo off
setlocal
cd /d "%~dp0"

set "NAME="
for /r %%F in (*.vcxproj) do (
    set "NAME=%%~nF"
    set "PROJ=%%~dpF"
)
if not defined NAME goto noproj

set "EXE=%~dp0x64\Release\%NAME%.exe"
if not exist "%EXE%" set "EXE=%PROJ%x64\Release\%NAME%.exe"
if not exist "%EXE%" set "EXE=%~dp0Release\%NAME%.exe"
if not exist "%EXE%" set "EXE=%PROJ%Release\%NAME%.exe"
if not exist "%EXE%" goto noexe
echo Using %EXE%

set "PKG=%~dp0Package\%NAME%"
if exist "%PKG%" rmdir /S /Q "%PKG%"
mkdir "%PKG%"

robocopy "%PROJ%." "%PKG%" /S /XD x64 Debug Release Package .vs .git /XF *.cpp *.c *.h *.hpp *.vcxproj *.filters *.user *.sln *.slnx *.rc *.aps *.lib *.exp *.pdb *.ilk *.log *.exe *.zip *.bat .gitignore .gitattributes savegame.dat crash_log.txt
if errorlevel 8 goto fail

copy /Y "%EXE%" "%PKG%\"
if not exist "%PKG%\%NAME%.exe" goto noexecopy
for %%D in ("%EXE%\..\*.dll") do copy /Y "%%~fD" "%PKG%\"

powershell -NoProfile -Command "Compress-Archive -Path $env:PKG -DestinationPath ($env:NAME + '.zip') -Force"
if errorlevel 1 goto fail

echo.
dir /B "%PKG%"
echo.
echo DONE: %~dp0%NAME%.zip
pause
exit /b 0

:noproj
echo No .vcxproj found. Put this file in the same folder as your solution.
goto fail
:noexe
echo No Release exe found for %NAME%. In Visual Studio pick Release and x64, then Rebuild Solution.
goto fail
:noexecopy
echo The exe did not copy. Check your antivirus protection history.
:fail
echo PACKAGING FAILED
pause
exit /b 1
