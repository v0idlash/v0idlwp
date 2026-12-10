<p align="center">
  <img src="assets/icon.svg" width="128" height="128" alt="v0idlwp icon">
</p>

<h1 align="center">v0idlwp</h1>

<p align="center">
A lightweight native Windows app that plays an MP4 video as your desktop
wallpaper.
</p>

## What it is

v0idlwp draws a video behind your desktop icons on the Windows wallpaper layer.
It is a small Win32/C program with a simple GUI and tray controls — no browser
engine and no runtime to install.

## Features

- **MP4 video wallpaper** with hardware‑accelerated decoding through Media
  Foundation.
- **Import videos** from the GUI.
- **Playback speed** from 25% to 1000%.
- **Loop** toggle and quick Start/Stop controls.
- **Display controls** — darkness overlay, render width, full resolution, and
  antialiasing.
- **Optional ASCII mode** — render the video as text with adjustable cell size,
  polychrome tinting, a full character ramp, and selectable fonts.
- **Tray controls** — pause/resume, show/hide wallpaper, and exit.
- **Live changes** — speed, width, and ASCII settings update while playing.
- **Remembers your video and settings** between runs.
- **Single instance** — launching again brings back the running window.
- **Restores your original wallpaper** when hidden or closed.

## Requirements

- **Windows 10 or 11, 64‑bit**
- Media Foundation (included with Windows) for H.264 video
- [TinyCC](https://bellard.org/tcc/) (x86_64) to build from source

## Build

```bat
build.bat
```

The build produces `bin\v0idlwp.exe`.

If TinyCC is not on your `PATH`, point the build at it first:

```bat
set TCC=C:\path\to\tcc.exe
build.bat
```

`build.bat` checks `%TCC%` first, then looks for `tcc.exe` on `PATH`, and prints
setup instructions if it cannot find a compiler.

## Usage

1. Run `bin\v0idlwp.exe`.
2. Click **Import** and choose an MP4.
3. Click **Start**.
4. Use the **Playback**, **Display**, and **ASCII** tabs to adjust it live.
5. Right‑click the tray icon for pause, hide, and exit.

Typing a value into a number box applies it when you press **Enter** or click
elsewhere. Sliders apply as you drag or release them.

## Notes

- **Sound** is best‑effort and may drift from the video; video playback is the
  main feature.
- Playback depends on the video codec being supported by Windows/your GPU.
  Unsupported files show a status message instead of playing.
- The wallpaper is drawn behind the desktop; UAC and lock‑screen desktops are
  not covered.

## License

MIT — see [LICENSE](LICENSE).
