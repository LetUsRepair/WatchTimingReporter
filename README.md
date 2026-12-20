# Watch Positional Timing Reporter

[![Build and Release](https://github.com/LetUsRepair/WatchTimingReporter/actions/workflows/build-and-release.yml/badge.svg)](https://github.com/LetUsRepair/WatchTimingReporter/actions/workflows/build-and-release.yml)
[![Latest Release](https://img.shields.io/github/v/release/LetUsRepair/WatchTimingReporter?color=9e7328&label=Latest%20Release)](https://github.com/LetUsRepair/WatchTimingReporter/releases/latest)
![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![Qt 6](https://img.shields.io/badge/Qt-6-41CD52?logo=qt&logoColor=white)
![Platforms](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-lightgrey)

A lightweight, cross-platform desktop utility for hobbyist and independent watchmakers to generate clean, printable **Positional Timing Reports** in PDF format after servicing or regulating mechanical watches.

Instead of manually calculating positional averages and formatting spreadsheets, enter the six bench timegrapher measurements (`DU`, `DD`, `CU`, `CD`, `CL`, `CR`) and watch specifications, optionally attach a photo of the timepiece, and export a single-page A4 vector PDF ready to print or email to the watch owner.

---

## Features

* **6-Position Timegrapher Entry:** Dedicated inputs for Rate (`s/d`), Amplitude (`°`), and Beat Error (`ms`) across Dial Up, Dial Down, Crown Up, Crown Down, Crown Left, and Crown Right.
* **Automatic Metric Calculation:** Computes mean daily rate, maximum positional delta (highest minus lowest rate), average amplitude, and average beat error automatically as you type.
* **Quality Standard Presets & Custom Targets:** Built-in threshold presets (*Good quality*, *Chronometer / High grade*, *Vintage / Everyday*, and *Custom*) with color-coded pass/check indicators on the finished report.
* **Plain-English Owner Summary:** Dynamically drafts an easy-to-read summary paragraph explaining bench performance in non-technical terms for the watch owner, with an option to unlock and customize the text manually.
* **Watch Photo Embedding:** Supports optional image attachment (`.png`, `.jpg`, `.jpeg`, `.bmp`, `.webp`) scaled cleanly into the customer & watch header card.
* **Zero-Dependency Vector PDF Output:** Renders crisp 300 DPI A4 PDFs natively via Qt's `QPdfWriter` without requiring external PDF tools or LaTeX installations.

---

## Download & Installation

Pre-compiled binaries for **Windows (64-bit)** and **Linux (x86_64)** are published automatically on the [**Releases**](https://github.com/LetUsRepair/WatchTimingReporter/releases/latest) page.

### Windows
1. Download `WatchTimingReporter-vX.Y.Z-Windows-x64.zip` from the latest release.
2. Extract the `.zip` folder anywhere on your PC.
3. Run `WatchTimingReporter.exe`. *(Note: Because the binary is not commercially code-signed, Windows SmartScreen may prompt on first launch—click **More info** $\rightarrow$ **Run anyway**.)*

### Linux (AppImage)
1. Download `WatchTimingReporter-vX.Y.Z-Linux-x86_64.AppImage` from the latest release.
2. Make it executable and run:
   ```bash
   chmod +x WatchTimingReporter-v*-Linux-x86_64.AppImage
   ./WatchTimingReporter-v*-Linux-x86_64.AppImage
   ```

---

## Report Preview (Screenshot)

(Coming Soon...)

<!-- ![Sample Positional Timing Report](docs/report-preview.png) -->

---

## Building from Source

### Prerequisites
* **CMake** 3.21 or newer
* **C++17** compatible compiler (GCC, Clang, or MSVC)
* **Qt 6** (`Widgets` and `Gui` modules)

### Linux (Debian / Ubuntu / Kali)
```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build qt6-base-dev

cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/WatchTimingReporter
```

### Cross-Compiling a Standalone Windows `.exe` from Linux (via MXE)
If you have [MXE](https://mxe.cc/) configured with static `qt6-qtbase` (`x86_64-w64-mingw32.static`):
```bash
"$HOME/mxe/usr/bin/x86_64-w64-mingw32.static-cmake" \
    -DCMAKE_PREFIX_PATH="$HOME/mxe/usr/x86_64-w64-mingw32.static/qt6" \
    -B build-win -G Ninja -DCMAKE_BUILD_TYPE=Release

cmake --build build-win
```
This produces a single statically linked executable at `build-win/WatchTimingReporter.exe`.

---

## Versioning & Automated Releases

Project versioning is controlled by the single [`VERSION`](VERSION) file at the root of the repository, which is read directly by both `CMakeLists.txt` and GitHub Actions:

* **Pushing code without changing `VERSION`:** Runs CI builds on Windows and Linux to verify everything compiles cleanly without creating a new release.
* **Bumping `VERSION` (e.g., `1.0.0` $\rightarrow$ `1.1.0`) and pushing to `main`:** Automatically compiles both platforms, tags the commit (`v1.1.0`), and publishes a new GitHub Release with fresh Windows `.zip` and Linux `.AppImage` downloads.

---

## License

Released for personal and hobbyist horological use.
