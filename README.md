# Undertale — WASD & No-Minimize mod

A single drop-in `d3d9.dll` for the Steam / GameMaker **Undertale** on Windows.
No installer, no `data.win` editing, no AutoHotkey. Drop it in the game folder
and launch.

Two features, shipped as **three builds** so you can pick what you want:

| Download | WASD → arrows | Fullscreen won't minimize |
|----------|:---:|:---:|
| [`Undertale_WASD.zip`](dist/Undertale_WASD.zip) | ✅ | — |
| [`Undertale_NoMinimize.zip`](dist/Undertale_NoMinimize.zip) | — | ✅ |
| [`Undertale_WASD_NoMinimize.zip`](dist/Undertale_WASD_NoMinimize.zip) | ✅ | ✅ |

## Install

1. Download one zip above.
2. Unzip it into your Undertale folder (the one with `Undertale.exe`).
3. Launch the game.

Remove it by deleting `d3d9.dll`.

## Controls (WASD builds)

- `W A S D` — move (mapped to the arrow keys)
- `` ` `` (backtick / tilde) — toggle WASD on/off. Turn it **off** to type
  `W/A/S/D` as letters (naming the fallen human), then back on.

## How it works

Undertale statically imports `d3d9.dll`, whose real copy lives in
`System32`. This file pretends to be `d3d9.dll`: it loads the real one and
forwards every graphics export straight through, then adds only:

- **WASD** — a low-level keyboard hook that swaps the WASD virtual-keys for the
  arrow keys via `SendInput` (marked to avoid re-entrancy), gated to when
  Undertale is the focused window.
- **No-minimize** — wraps `Direct3DCreate9`/`Direct3DCreate9Ex` and hooks
  `CreateDevice`/`Reset` to force `Windowed = TRUE` and restyle the window
  borderless covering the monitor. Exclusive fullscreen is what minimizes on
  focus loss; borderless windowed looks identical and never does.

Because the real d3d9 lives in System32, nothing in the game folder is
overwritten — it's a pure drop-in.

## Build from source

Needs MSVC (x86). Run `build_all.bat` — it runs the keymap self-check, then
builds all three variants into `out\wasd`, `out\nomin`, `out\both`.

```
build_all.bat
```

Variants are compile-flag gated: `/DFEATURE_WASD`, `/DFEATURE_NOMIN`, or both.

## Compatibility / caveats

- Windows, 32-bit Undertale (the standard Steam/GameMaker build).
- Borderless conversion is the fix for **exclusive**-fullscreen minimize; if a
  build ever fails to start or the game monitor goes black, just delete
  `d3d9.dll`.
- Made with [Claude Code](https://claude.com/claude-code).
