@echo off
setlocal EnableDelayedExpansion

echo [iWaitX Mod] Starting build...
echo.

:: ── locate MSBuild (VS 2022 / 2019 / 2017) ───────────────────────────────
set "MSBUILD="
for %%p in (
  "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe"
  "C:\Program Files (x86)\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe"
  "C:\Program Files (x86)\Microsoft Visual Studio\2022\Professional\MSBuild\Current\Bin\MSBuild.exe"
  "C:\Program Files (x86)\Microsoft Visual Studio\2022\Enterprise\MSBuild\Current\Bin\MSBuild.exe"
  "C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe"
  "C:\Program Files\Microsoft Visual Studio\2022\Professional\MSBuild\Current\Bin\MSBuild.exe"
  "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\MSBuild\Current\Bin\MSBuild.exe"
  "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\MSBuild\Current\Bin\MSBuild.exe"
  "C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\MSBuild\Current\Bin\MSBuild.exe"
) do (
  if exist %%p (
    set "MSBUILD=%%~p"
    goto :found_msbuild
  )
)
echo [ERROR] MSBuild not found.  Please open the .sln in Visual Studio and build there.
pause & exit /b 1
:found_msbuild
echo [OK] MSBuild: !MSBUILD!

:: ── locate NuGet ──────────────────────────────────────────────────────────
set "NUGET="
where nuget >nul 2>&1 && set "NUGET=nuget"

if not defined NUGET (
  if exist "%~dp0\.nuget\nuget.exe" set "NUGET=%~dp0\.nuget\nuget.exe"
)

if not defined NUGET (
  echo [INFO] nuget.exe not found in PATH — downloading...
  if not exist "%~dp0\.nuget" mkdir "%~dp0\.nuget"
  powershell -NoProfile -Command "Invoke-WebRequest -Uri 'https://dist.nuget.org/win-x86-commandline/latest/nuget.exe' -OutFile '%~dp0\.nuget\nuget.exe'"
  set "NUGET=%~dp0\.nuget\nuget.exe"
)

:: ── restore NuGet packages ────────────────────────────────────────────────
echo [INFO] Restoring NuGet packages...
"%NUGET%" restore "%~dp0GoldenMacro.sln" -PackagesDirectory "%~dp0packages"
if errorlevel 1 (
  echo [ERROR] NuGet restore failed.
  pause & exit /b 1
)
echo [OK] Packages restored.

:: ── copy UI assets next to the exe after build ───────────────────────────
:: We handle this via a post-build step below — but also ensure bin/ exists
if not exist "%~dp0bin\Release" mkdir "%~dp0bin\Release"

:: ── build Release ─────────────────────────────────────────────────────────
echo [INFO] Compiling Release^|x64...
"!MSBUILD!" "%~dp0GoldenMacro.sln" /p:Configuration=Release /p:Platform=x64 /m /nologo /v:minimal
if errorlevel 1 (
  echo [ERROR] Build failed.  Check output above for errors.
  pause & exit /b 1
)

:: ── single-file exe: NO ui/ folder copy needed ────────────────────────────
:: All UI + .png/.svg/fonts are embedded in the exe (RCDATA) and served from
:: memory via WebResourceRequested. Just clean any stale ui/ folder.
if exist "%~dp0bin\Release\ui" rmdir /s /q "%~dp0bin\Release\ui"
copy /y "%~dp0bin\Release\iWaitXMod.exe" "%~dp0iWaitXMod.exe" >nul

echo.
echo ============================================================
echo  Build successful! SINGLE-FILE:
echo  Exe:  %~dp0bin\Release\iWaitXMod.exe
echo  Copy: %~dp0iWaitXMod.exe  (send only this file to others)
echo ============================================================
pause
