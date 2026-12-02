@echo off
setlocal
rem GoldenMacro one-click Release build: no prompts, no pause, exit code out.
rem NOTE: run the full build.bat once first (NuGet restore + toolchain check).

set "ROOT=%~dp0"

if not exist "%ROOT%packages" (
  echo [ERROR] packages\ missing - run build.bat once first.
  exit /b 1
)

set "MSBUILD="
for %%p in (
  "C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe"
  "C:\Program Files (x86)\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe"
  "C:\Program Files\Microsoft Visual Studio\2022\Professional\MSBuild\Current\Bin\MSBuild.exe"
  "C:\Program Files (x86)\Microsoft Visual Studio\2022\Professional\MSBuild\Current\Bin\MSBuild.exe"
  "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\MSBuild\Current\Bin\MSBuild.exe"
  "C:\Program Files (x86)\Microsoft Visual Studio\2022\Enterprise\MSBuild\Current\Bin\MSBuild.exe"
  "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe"
) do (
  if exist %%p (
    set "MSBUILD=%%~p"
    goto :got_msbuild
  )
)
echo [ERROR] MSBuild not found. Install VS 2022 or run build.bat.
exit /b 1

:got_msbuild
"%MSBUILD%" "%ROOT%GoldenMacro.sln" /p:Configuration=Release /p:Platform=x64 /m /nologo /v:minimal
if errorlevel 1 (
  echo [ERROR] Build failed.
  exit /b 1
)

copy /y "%ROOT%bin\Release\iWaitXMod.exe" "%ROOT%iWaitXMod.exe" >nul
echo [OK] iWaitXMod.exe ready.
