# iWaitX Mod

Overlay + macro engine for Minecraft PvP (Crystal / Anchor / Sword / Mace / Modern).
Win32 + WebView2, single-file `.exe` — the whole UI (`ui/`) is compiled into the exe as RCDATA, nothing needs to be copied alongside it.

- Hide/show with `Insert`, always-on-top, streamproof mode
- Macro engine: SendInput / runners / hooks (ported from `golden-macro-master`)
- "Only in Minecraft" setting — macros only fire while a Minecraft / GLFW window is focused

## Download the ready .exe

Open the **Releases** tab on the right side of the GitHub page and download `iWaitXMod.exe` from the latest release.
It's a single file — copy it anywhere and run it. Nothing to install besides the WebView2 Runtime (ships with Windows 10/11 by default).

> If Windows Defender / SmartScreen blocks the file (normal for unsigned exes from GitHub):
> click `More info` → `Run anyway`.

## Build requirements

- Windows 10/11 x64
- [Visual Studio 2022](https://visualstudio.microsoft.com/downloads/) with the workload:
  - ✅ `Desktop development with C++`
  - ✅ `MSVC v143` + `Windows 10/11 SDK`
- Nothing else — NuGet (`Microsoft.Web.WebView2`, `WIL`) is fetched automatically by `build.bat`.

## Build (easiest)

```bat
build.bat
```

The script will:
1. locate MSBuild (VS 2022 / 2019),
2. download `nuget.exe` if missing,
3. restore packages into `packages/`,
4. build `Release|x64`,
5. copy the result to `iWaitXMod.exe` in the root folder.

Output:

| File | Description |
|---|---|
| `bin\Release\GoldenMacro.exe` | freshly built exe |
| `iWaitXMod.exe` (repo root) | copy — **send this file to others / attach it to releases** |

Manual (Visual Studio):

1. Open `GoldenMacro.sln`,
2. wait for the NuGet restore,
3. select `Release` + `x64`,
4. `Build → Build Solution` (`Ctrl+Shift+B`).

Manual (console):

```bat
"C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" GoldenMacro.sln /p:Configuration=Release /p:Platform=x64 /m
```

## Project structure

```
GoldenMacro.sln      - solution (VS 2022, v143, x64)
GoldenMacro.vcxproj  - project (MT runtime, WebView2 static link)
build.bat               - one-click build
packages.config         - WebView2 1.0.2739.15 + WIL 1.0.240803.1
src/
  main.cpp              - GUI (WebView2) + macro engine
  resource.h / rc       - icon + embedded UI (RCDATA)
ui/
  index.html / app.js / style.css / colorpicker.js
  assets/               - png / svg / Minecraft fonts
```

## How to add/change UI

The UI is served from memory (`WebResourceRequested`), so after changing files in `ui/` just rebuild — `resource.rc` links them automatically as `RCDATA`.
New file = add `IDR_... RCDATA` in `src/resource.rc` + `#define` in `src/resource.h` + handling in `main.cpp`.

## GitHub release (how to ship the .exe)

Manual:

1. Build: `build.bat` → you get `iWaitXMod.exe`.
2. On GitHub: `Releases → Draft a new release` → tag e.g. `v1.0.0`.
3. Drag `iWaitXMod.exe` into `Attach binaries` and click `Publish release`.

Automatic (this repo has a workflow):
just push a tag:

```bash
git tag v1.0.0
git push origin v1.0.0
```

and GitHub Actions will build `Release|x64` and attach `iWaitXMod.exe` to the release.

## Settings / binds

All options are set in the GUI and sent to C++ via the `set:<mod>:<field>:<value>` / `en:<mod>:<0|1>` bridge (`ApplySetting` in `src/main.cpp`).
Key binds are mapped by `KeyNameToVk` (letters, `F1–F24`, arrows, `Mouse4/Mouse5`, `Space`, `Shift`, etc.).
