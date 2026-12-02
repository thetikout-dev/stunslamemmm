# Changelog

## v1.6.0 — 2026-10-14

Single-file build: download **GoldenMacro.exe** below.

### 198-parity: 8 nowych modułów (opcje + kod + GUI 1:1)

- **Slow HitCrystal** — te same sloty co HitCrystal, wolniejsza pętla (`V / 2 / 3 / 50-62`)
- **Offhand Hotbar Totem** (`8 / F / 50-62`), **Anchor Pearl** (`5 / 6 / 8 / 50-62`)
- **Sprint** (trzyma sprint), **W Tap** (`W / 40-52`)
- **Breach Swap** (`5 / 1`), **Spear Attribute Swap** (`6 / 1`) — `50-62`
- **Cart** basic (`1 / 2 / 3 / 175-218`)
- Każdy moduł: keybind + sloty + `Delay` / `Delay Max` (losowanie MIN-MAX jak w 198)

### Safe Anchor 1:1

- Sekwencja: anchor (stawia) → glow (ładuje) → glow (stawia blok) → totem, bez wybuchu
- Bez flicka — w dół celuje gracz; opcje `G / Q / 5 / MOUSE5 / 75-93`

### Mniejsze

- `KeyNameToVk` przyjmuje wielkoliterowe nazwy z 198 (`SHIFT`, `MOUSE5`, `CTRL`)
- AutoHitCrystal na jednym delayu MIN-MAX (50-62) zamiast suwaków CPS

## v1.5.0 — 2026-10-11

Single-file build: download **GoldenMacro.exe** below.

### Safe Anchor split

- **Safe Anchor** (flick): place, charge, smooth flick down + place glowstone, ends on totem — never explodes. Configurable flick distance, steps and step delay.
- **Crouch Safe Anchor** (classic): place, charge, sneak-place glowstone, totem swap and detonate. Tick-based pacing.
- Concurrent slot+click input so slot switches land in the same game tick.

### Smaller touches

- `build-exe.bat`: one-click no-pause Release build.
- Creator limit raised to 20 custom macros.

## v1.4.0 — 2026-10-08

Single-file build: download **GoldenMacro.exe** below.

### Macro Creator (new Creator tab)

- Build your own macros from blocks: Key, Left click, Right click, Delay (ms).
- Up to 8 macros, 24 blocks each; custom name, trigger bind, power switch.
- Blocks reorder with arrows; macros persist across restarts; holding the trigger repeats.

### Collapsible cards

- Click a module header (or chevron) to collapse it to header-only: macro keeps running, settings hide.

### Smaller touches

- Escape while rebinding clears the bind to `None` (open key exempt — it only cancels).
- Creator tab icon: crafting table. Titlebar credit "by c4xy" (now "by iWaitX App") in white.

## v1.3.0 — 2026-10-08

Single-file build: download **GoldenMacro.exe** below.

### Humanize clicks (Settings → HUMANIZE)

- Random press hold (min–max ms) on every click, plus a random release gap after spam clicks.
- One-shot combos (lunge, anchors) stay sample-exact — gaps apply to spam loops only.

## v1.2.0 — 2026-10-07

Single-file build: download **GoldenMacro.exe** below.

### Custom background (Settings → BACKGROUND)

- 4 modes: Theme glow / solid Color / Gradient (2 colors + angle) / Image (JPG, PNG, animated GIF).
- Image options: Blur + Dim sliders, thumbnail preview; large files spill over to IndexedDB.
- Panels turn translucent when a custom background is active so it shines through.

### Fixes

- Unified modal (alert/confirm/prompt) could never close — missing keyframes plus no fallback. Both fixed.
- Background symbol fixes from v1.1.1.

### AutoHitCrystal rework

- Places obsidian once, then while held spams RMB at Place CPS (default 15) and LMB at Break CPS (default 6) — independent clocks, short pulses.

## v1.1.1 — 2026-10-07

- Fixed broken symbols in the v1.1.0 release notes (encoding).
- Onboarding step 3 now shows a real power-button icon instead of a lookalike character.

## v1.1.0 — 2026-10-07

Single-file build: download **GoldenMacro.exe** from the release — no installer, no extra files.

### First-run onboarding

- Animated "How to use macro" intro on first launch: blurred live GUI behind, staggered steps, Minecraft item icons, glowing Insert keycap.
- Covers: Insert shows/hides the macro, you must set your own binds, macros fire only in Minecraft.
- Reopen anytime with the **?** button in the titlebar.

### Keybind fixes

- Backtick (`` ` ``), punctuation (`- = [ ] \ ; ' , . /`), Numpad keys and RMB now work as binds — previously they were silently dead (mapped to 0).
- RMB can now trigger macros and drive hold-to-spam modules.
- The mouse hook now ignores synthetic clicks, so a macro bound to a mouse button can't retrigger itself off its own clicks.

### Macro engine: hold-to-repeat

- One-shot macros (anchor, pearl catch, key pearl, cart, …) keep firing while the trigger is **held** — pressing W or any movement key no longer kills the burst (Windows stops auto-repeating a held key as soon as another key goes down; the macro now tracks the physical key state instead).
- Tapping still fires exactly once.
- Repeats of the running macro's own trigger are swallowed so they can't leak into the game (no more hotbar swaps mid-combo); every other key passes through, movement keeps working.
- Repeats respect panic key, chat pause and Minecraft focus (alt-tabbing mid-hold can't spray inputs on the desktop).

### Safe Anchor rework

- New order: **place anchor → charge/fill → sneak → place glowstone** (a sneaked click with glowstone places the block instead of charging; glowstone dust just tops up the charge).
- Reliable sneak: explicit left-Shift scancode + settle delay before the click; Shift is always released, even on abort.

### Triggerbot: W-tap / S-tap

- New **W-tap** toggle — releases W briefly before each hit, then holds it again (sprint reset; only acts while W is physically held, so it never moves you on its own).
- New **S-tap** toggle — quick S press before each hit (skipped while S is already held).
- New **Tap time** slider (20–300 ms, default 80).
