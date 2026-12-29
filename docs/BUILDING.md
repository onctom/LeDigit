# Building LeDigit

## Common requirements

- A C++20 compiler (GCC, Clang, Apple Clang or MSVC).
- CMake **3.22 or newer**.
- Git, if CMake has to download JUCE.
- JUCE **9.0.7**. CMake looks for a local checkout in this order:
  1. the `JUCE_DIR` cache variable / environment variable, when set;
  2. `~/JUCE` (or `%USERPROFILE%\JUCE` on Windows), when present;
  3. a `FetchContent` download of JUCE 9.0.7 from GitHub.

AMY is vendored in `third_party/amy`, so it needs no download and no extra packages.

LeDigit builds the **VST3** and **Standalone** targets on Linux and Windows. On macOS the **AU** instrument is built as well. Plug-ins are **not** copied into system folders automatically; this keeps builds reproducible and avoids administrator permissions.

To use a local JUCE checkout in any command below, add:

```sh
-DJUCE_DIR=/absolute/path/to/JUCE
```

or export `JUCE_DIR` before running a helper script. The build fails clearly if neither a local JUCE tree nor network access to GitHub is available.

---

## CMake presets and helper scripts

`CMakePresets.json` provides matched configure, build and test presets:

| Preset | Platform | Generator | Notes |
| --- | --- | --- | --- |
| `linux-ninja` | Linux | Ninja | Release, VST3 + Standalone + tests, `build/linux` |
| `macos-ninja` | macOS | Ninja | Apple Silicon (`arm64`) Release, `build/macos` |
| `macos-universal` | macOS | Xcode | Universal (`arm64;x86_64`) Release, `build/macos-universal` |
| `windows-ninja` | Windows | Ninja + MSVC | Release, VST3 + Standalone + tests, `build/windows-ninja` |
| `windows-ninja-dev` | Windows | Ninja + MSVC | Debug + preview + tests, `build/windows-ninja-dev` |
| `windows-vs2022` | Windows | Visual Studio 17 2022 | x64 Release, `build/windows` |

Helper scripts wrap these presets:

```sh
# Linux
./Scripts/build-linux.sh                   # linux-ninja
./Scripts/build-linux.sh linux-ninja

# macOS
./Scripts/build-macos.sh                   # macos-universal (Xcode)
./Scripts/build-macos.sh macos-ninja       # Apple Silicon only (Ninja)
./Scripts/build-macos.sh macos-universal

# Windows (Developer PowerShell for VS 2022)
.\Scripts\build-windows.ps1                # windows-ninja
.\Scripts\build-windows.ps1 -Preset windows-ninja-dev
.\Scripts\build-windows.ps1 -Preset windows-vs2022
```

Each script detects `~/JUCE` (or `%USERPROFILE%\JUCE`) when `JUCE_DIR` is not set, configures, builds and runs the tests.

---

## macOS

### 1. Install tools

Install **Xcode** and its command-line tools. CMake and Ninja are available from Homebrew:

```sh
xcode-select --install
brew install cmake ninja
```

The project targets macOS 11 or newer. The universal configuration builds `arm64` and `x86_64`.

### 2A. Native Apple Silicon build with Ninja

```sh
./Scripts/build-macos.sh macos-ninja
```

Or manually:

```sh
cmake --preset macos-ninja
cmake --build --preset macos-ninja --parallel
ctest --preset macos-ninja --output-on-failure
```

For an Intel-only build, configure directly:

```sh
cmake -S . -B build-intel -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=x86_64
cmake --build build-intel --parallel
ctest --test-dir build-intel --output-on-failure
```

### 2B. Universal build with Xcode

```sh
./Scripts/build-macos.sh
```

Or manually:

```sh
cmake --preset macos-universal
cmake --build --preset macos-universal --config Release --parallel
ctest --preset macos-universal --output-on-failure
```

You can also open `build/macos-universal/LeDigit.xcodeproj` in Xcode, select the `LeDigit_VST3`, `LeDigit_AU`, or `LeDigit_Standalone` scheme, and build with **Product → Build**.

### 3. Built products

JUCE writes products below `build/<preset>/LeDigit_artefacts/Release/`:

```text
VST3/LeDigit.vst3
AU/LeDigit.component
Standalone/LeDigit.app
```

For Xcode and Ninja Release builds the bundles live under the `Release/` subfolder, for example `build/macos-universal/LeDigit_artefacts/Release/VST3/LeDigit.vst3`.

Copy the desired bundles to your per-user plug-in folders:

```sh
cp -R build/macos-universal/LeDigit_artefacts/Release/VST3/LeDigit.vst3 ~/Library/Audio/Plug-Ins/VST3/
cp -R build/macos-universal/LeDigit_artefacts/Release/AU/LeDigit.component ~/Library/Audio/Plug-Ins/Components/
```

Restart or rescan plug-ins in your DAW afterwards. The Standalone application can be launched directly from the build tree.

The AU is a MusicDevice instrument (`aumu`) with manufacturer code `Onct` and plug-in code `LDGT`. It can be verified with:

```sh
auval -a
auval -v aumu LDGT Onct
```

### 4. Distribution signing

A local, unsigned development build can normally be used on the machine that built it. Public distribution should use a valid Developer ID signature and an appropriately signed, notarized delivery package. Do not use ad-hoc signatures as a substitute for a distribution signature.

---

## Windows

LeDigit builds as a 64-bit VST3 plug-in, a Standalone application, and the tests using MSVC (Visual Studio 2022 or Build Tools 2022) and CMake. The recommended workflow is **Ninja + MSVC** from a Visual Studio Developer PowerShell; the Visual Studio 17 2022 solution preset is also available for IDE debugging.

### 1. Install tools

| Tool | Notes |
| --- | --- |
| Visual Studio 2022 or Build Tools 2022 | Install the **Desktop development with C++** workload (MSVC v143 and a Windows 10/11 SDK). |
| CMake 3.22+ | The Visual Studio CMake component or a standalone install is fine. |
| Ninja | Required for the `windows-ninja` and `windows-ninja-dev` presets. Visual Studio's bundled Ninja also works. |
| Git for Windows | Needed only when CMake downloads JUCE. |

Install standalone tools with one of:

```powershell
winget install Kitware.CMake
winget install Ninja-build.Ninja
winget install Git.Git
```

or:

```powershell
choco install cmake ninja git -y
```

Open a new **Developer PowerShell for VS 2022** after installing. Verify the toolchain:

```powershell
cl
cmake --version
ninja --version
```

The helper script also detects a Visual Studio or Build Tools installation through `vswhere` and enters its x64 developer shell automatically when `cl`, CMake, or Ninja are not already on `PATH`.

### 2. Build with the helper script

From the repository root:

```powershell
# Release build with Ninja + MSVC (VST3 + Standalone + tests) - default
.\Scripts\build-windows.ps1

# Debug build with the preview tool and tests
.\Scripts\build-windows.ps1 -Preset windows-ninja-dev

# Visual Studio 17 2022 solution, Release configuration
.\Scripts\build-windows.ps1 -Preset windows-vs2022

# Point at a JUCE checkout in a custom location
.\Scripts\build-windows.ps1 -Preset windows-ninja -JuceDir C:\JUCE
```

If script execution is disabled on your machine, either run `Set-ExecutionPolicy -Scope Process Bypass` in the current PowerShell session or invoke CMake directly as shown below.

### 3. Build with CMake presets directly

From a **Developer PowerShell for VS 2022**:

```powershell
# Release with Ninja + MSVC (VST3 + Standalone + tests)
cmake --preset windows-ninja
cmake --build --preset windows-ninja --parallel
ctest --preset windows-ninja --output-on-failure

# Debug with preview tool and tests
cmake --preset windows-ninja-dev
cmake --build --preset windows-ninja-dev --parallel
ctest --preset windows-ninja-dev --output-on-failure

# Visual Studio 17 2022 solution
cmake --preset windows-vs2022
cmake --build --preset windows-vs2022 --config Release --parallel
ctest --preset windows-vs2022 --output-on-failure
```

After configuring `windows-vs2022`, open `build\windows\LeDigit.sln` to build and debug in Visual Studio. Choose **Release / x64** and build `LeDigit_VST3`, `LeDigit_Standalone`, or `ALL_BUILD`.

An ARM64 generator can be selected with `-A ARM64` on an ARM64 Windows development machine with the corresponding Visual Studio tools installed. Use a separate build directory when switching architectures.

### 4. Built products

Ninja and Visual Studio write products below the preset's build directory:

```text
build\windows-ninja\LeDigit_artefacts\Release\VST3\LeDigit.vst3
build\windows-ninja\LeDigit_artefacts\Release\Standalone\LeDigit.exe
```

For `windows-vs2022` the paths are below `build\windows\LeDigit_artefacts\Release\...`.

Install VST3 for the current user by copying the whole `LeDigit.vst3` **folder** to:

```text
%LOCALAPPDATA%\Programs\Common\VST3
```

The system-wide location is `C:\Program Files\Common Files\VST3`, but copying there requires suitable administrator permissions. Keep the bundle directory intact; do not copy only its inner DLL. Restart or rescan plug-ins in the DAW.

For public releases, sign the VST3 DLL and Standalone executable with a trusted code-signing certificate.

### Windows troubleshooting

**`Generator Visual Studio 17 2022 could not find any instance of Visual Studio.`**
The Visual Studio solution generator requires an MSBuild installation. You do not need it to build LeDigit: use the default Ninja workflow (`.\Scripts\build-windows.ps1` or `cmake --preset windows-ninja`). Make sure the **Desktop development with C++** workload is installed. The helper script locates Build Tools through `vswhere` and loads its developer environment automatically.

**`cl` is not recognized.**
Open a **Developer PowerShell for VS 2022** (or *x64 Native Tools Command Prompt for VS 2022*) and run the command again. If you only installed Build Tools, use the Developer PowerShell installed with them.

**`Ninja` was not found.**
Install Ninja (`winget install Ninja-build.Ninja`) and reopen the terminal, or use `.\Scripts\build-windows.ps1 -Preset windows-vs2022`. Visual Studio's bundled Ninja is added to `PATH` by the helper script when present.

**`CMake` was not found.**
Install CMake 3.22 or newer and reopen the terminal, or use the CMake component bundled with Visual Studio.

**CMake fails while downloading JUCE (FetchContent).**
Configure behind a proxy, or clone JUCE locally:

```powershell
git clone --branch 9.0.7 --depth 1 https://github.com/juce-framework/JUCE.git "$HOME\JUCE"
```

The build detects `%USERPROFILE%\JUCE` automatically; alternatively pass `-JuceDir C:\JUCE` to the script or `-DJUCE_DIR=C:\JUCE` to CMake.

**`LeDigitTests.exe` fails to start with a missing DLL.**
Run it from a Developer PowerShell so the MSVC runtime is on `PATH`, or use `ctest --preset <preset> --output-on-failure`.

**The host does not list the plug-in after copying.**
Make sure the host is 64-bit, the complete `LeDigit.vst3` folder (not only `LeDigit.vst3\Contents\x86_64-win\LeDigit.vst3`) is in the VST3 folder, and the host rescans that location. Some hosts also require the plug-in to be installed before they are started.

**Builds are slow or antivirus scans every object file.**
Add the `build` folder and your JUCE checkout to Windows Defender exclusions for faster iteration.

---

## Linux

### 1. Install tools

Debian/Ubuntu package names:

```sh
sudo apt update
sudo apt install build-essential cmake ninja-build git pkg-config \
  libasound2-dev libfreetype6-dev libfontconfig1-dev \
  libx11-dev libxext-dev libxrandr-dev libxinerama-dev libxcursor-dev \
  libgl1-mesa-dev
```

Package names differ on other distributions. JACK development packages are optional and only needed for JACK support in the Standalone application.

### 2. Build and test

Using the helper script:

```sh
./Scripts/build-linux.sh
```

Or manually with the preset:

```sh
cmake --preset linux-ninja
cmake --build --preset linux-ninja --parallel
ctest --preset linux-ninja --output-on-failure
```

Or directly without presets:

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

### 3. Built products and installation

```text
build/linux/LeDigit_artefacts/Release/VST3/LeDigit.vst3
build/linux/LeDigit_artefacts/Release/Standalone/LeDigit
```

Copy the complete bundle to your per-user VST3 directory:

```sh
mkdir -p ~/.vst3
cp -R build/linux/LeDigit_artefacts/Release/VST3/LeDigit.vst3 ~/.vst3/
```

The Standalone executable can be run straight from the build directory:

```sh
./build/linux/LeDigit_artefacts/Release/Standalone/LeDigit
```

If the Standalone shows no audio devices, make sure ALSA or JACK development libraries were present at configure time and that the user has permission to access the audio device (often membership of the `audio` group, followed by a new login session).

---

## Tests

Tests are enabled by default (`-DLEDIGIT_BUILD_TESTS=ON`). Run them with CTest for the selected preset:

```sh
ctest --preset linux-ninja --output-on-failure
```

or directly:

```sh
./build/linux/LeDigitTests_artefacts/Release/LeDigitTests
```

The test executable covers:

- the 32-program table, unique names, value ranges and bank/slot helpers;
- the 8-algorithm table, unique AMY routing indices, role masks and feedback assignment;
- the normalised feedback-to-AMY mapping and its clamping;
- the 31-parameter layout, default state and round-tripping through `applyProgram` and `applySound`;
- complete value-tree state serialisation to XML and restoration, including the program slot;
- audio-engine rendering: 48 kHz stereo, 44.1 kHz mono resampling, finite and limited output, audible RMS, sustain pedal (CC 64), pitch bend, program reload, CC 123 panic and stop/start lifecycle.

The tests run without audio hardware because AMY is configured with `AMY_AUDIO_IS_NONE`.

---

## Panel preview renderer

`LeDigitPreview` constructs the real processor and editor, paints the interface into an image, and writes a PNG without opening a window. Build it with `-DLEDIGIT_BUILD_PREVIEW=ON`:

```sh
cmake -S . -B build-preview -G Ninja -DCMAKE_BUILD_TYPE=Release -DLEDIGIT_BUILD_PREVIEW=ON
cmake --build build-preview --target LeDigitPreview --parallel
./build-preview/LeDigitPreview_artefacts/Release/LeDigitPreview docs/ledigit-panel.png 1500 840
```

On Windows the executable is `build-preview\LeDigitPreview_artefacts\Release\LeDigitPreview.exe` with Ninja, or under the `Release` configuration folder for Visual Studio. The renderer accepts an output path, a width and a height; the design canvas is 1500 × 840. Two optional positional arguments after the height select a program index (`0`–`31`) and the power state (`on` or `off`), for example:

```sh
./build-preview/LeDigitPreview_artefacts/Release/LeDigitPreview docs/standby.png 1500 840 17 off
```

The renderer uses a headless-friendly JUCE GUI initializer. On a Linux machine without a graphical session, run it under `xvfb-run` if the platform reports that no display is available.

---

## Continuous integration

`.github/workflows/build.yml` builds and tests LeDigit on `ubuntu-latest`, `windows-latest` and `macos-latest` for pushes, pull requests and manual dispatches:

- **Linux:** installs the JUCE Linux dependencies, configures `linux-ninja`, builds and runs CTest.
- **Windows:** enters the MSVC developer environment, configures `windows-ninja`, builds and runs CTest.
- **macOS:** configures `macos-universal`, builds the universal VST3, AU and Standalone bundles, and runs CTest.

JUCE is cached between runs under `build/<preset>/_deps/juce-src`. Each job uploads its plug-in and Standalone bundles as workflow artifacts.

---

## Notes on the build

- AMY is compiled as the static library `LeDigitAmy` with `AMY_SAMPLE_RATE=48000`, `BLOCK_SIZE_BITS=8`, `AMY_WAVETABLE`, `AMY_NO_MINIAUDIO` and `AMY_HOST_MIDI=1`, and is linked with the platform thread and math libraries. AMY warnings are disabled for that target only. AMY itself is portable C and builds natively for Apple Silicon (`arm64`) and universals; because JUCE owns MIDI input/output, `Source/AmyHostMidi.c` supplies the no-op `run_midi`, `stop_midi` and `midi_out` hooks that AMY's platform code expects. This avoids the missing `_run_midi`/`_stop_midi` link errors that AMY's unconfigured macOS path produces.
- `LeDigitAssets` embeds the oncTom logo and the Barlow Condensed typefaces with `juce_add_binary_data`.
- The VST3 target sets `JUCE_VST3_CAN_REPLACE_VST2=0`, `JUCE_WEB_BROWSER=0`, `JUCE_USE_CURL=0` and `JUCE_REPORT_APP_USAGE=0`.
- JUCE fetches or uses version 9.0.7. See [THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md) for its licence terms and for the AMY and font licences.
