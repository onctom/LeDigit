# LeDigit

**LeDigit** is a polyphonic four-operator FM sound module with a tactile, rack-style interface. It offers 16-voice polyphony, eight selectable operator routings, 32 original programs in four banks, per-operator envelopes, feedback, three global effects, and a backlit amber display. The audio engine is built on the open-source [AMY](https://github.com/shorepine/amy) synthesiser.

![LeDigit panel](docs/ledigit-panel.png)

## Highlights

- **Four-operator FM engine** with 16 voices, built on AMY and rendered at 48 kHz before high-quality resampling to the host rate.
- **Eight algorithms** with a live signal-flow diagram that highlights carriers, modulators and the feedback operator.
- **32 original programs** in four banks of eight slots:
  - A — KEYS & BELLS
  - B — PADS & STRINGS
  - C — BASS & LEAD
  - D — FX & PERCUSSION
- **Per operator:** frequency ratio (0.25x–16x), level, and independent attack, decay, sustain and release. An envelope screen in every operator card shows the current shape.
- **Global section:** algorithm selector, feedback, chorus, echo, reverb and master level.
- **Backlit amber LCD:** program slot and title, bank, algorithm name and formula, active voice count, and a PRESET / EDIT indicator.
- **Front-panel power switch:** STANDBY mode silences the output, ignores MIDI and clears held notes while keeping the engine clock running.
- **Playable MIDI:** velocity-sensitive notes, pitch bend (±2 semitones), sustain pedal (CC 64), and All Notes Off / All Sound Off (CC 120, CC 123).
- **Host integration:** 31 automatable parameters, 32 host programs, and complete session state recall (including edits).
- **Resizable 3D panel:** opens at 1040 × 582 and scales between 960 × 538 and 2400 × 1344 with a fixed 1500:840 aspect ratio.
- **Original branding:** LeDigit wordmark, oncTom logo and embossed rack hardware are drawn procedurally; Barlow Condensed typefaces are embedded.

## Quick start

1. Build or install the **VST3** plug-in (or the macOS **AU** / **Standalone** app). See [Building](#building).
2. Load LeDigit on a MIDI or instrument track in your DAW and route MIDI notes to it.
3. Pick a program with the bank and program buttons, or step through all 32 slots with **PREV** and **NEXT**.
4. Shape the sound with the operator knobs and the global strip. The LCD switches from **PRESET** to **EDIT** once a parameter differs from the stored program.
5. Save the session or preset in your DAW to recall the edited sound.

For a guided tour of every control, the algorithms, the program list and MIDI behaviour, see the **[user manual](docs/MANUAL.md)**.

## Plug-in formats

| Platform | Formats |
| --- | --- |
| Linux | VST3, Standalone |
| macOS | VST3, AU (MusicDevice instrument), Standalone |
| Windows | VST3, Standalone |

The plug-in is an instrument with a stereo output (mono output buses are also accepted), a company code of `Onct` and a plug-in code of `LDGT`.

## Building

Requirements: a C++20 compiler, CMake **3.22 or newer**, and Git if JUCE has to be downloaded. CMake uses a local JUCE 9.0.7 checkout from `JUCE_DIR`, then `~/JUCE` (or `%USERPROFILE%\JUCE` on Windows) when present; otherwise it fetches JUCE 9.0.7 with `FetchContent`. AMY is vendored in `third_party/amy`.

```sh
cmake --preset linux-ninja
cmake --build --preset linux-ninja --parallel
ctest --preset linux-ninja --output-on-failure
```

Helper scripts are provided for each platform:

```sh
./Scripts/build-linux.sh          # Linux, VST3 + Standalone + tests
./Scripts/build-macos.sh          # macOS universal, VST3 + AU + Standalone + tests
.\Scripts\build-windows.ps1       # Windows (Developer PowerShell), VST3 + Standalone + tests
```

Detailed, platform-specific instructions, plug-in install locations and troubleshooting are in **[docs/BUILDING.md](docs/BUILDING.md)**. Named presets in `CMakePresets.json` cover `linux-ninja`, `macos-ninja`, `macos-universal`, `windows-ninja`, `windows-ninja-dev` and `windows-vs2022`.

Useful CMake options:

| Option | Default | Purpose |
| --- | --- | --- |
| `LEDIGIT_BUILD_TESTS` | `ON` | Build the preset, parameter and audio-engine tests |
| `LEDIGIT_BUILD_PREVIEW` | `OFF` | Build the off-screen panel renderer |
| `JUCE_DIR` | empty | Use a local JUCE source tree instead of downloading it |

### Rendering the panel preview

The panel image above is rendered off-screen by `LeDigitPreview`:

```sh
cmake -S . -B build-preview -G Ninja -DCMAKE_BUILD_TYPE=Release -DLEDIGIT_BUILD_PREVIEW=ON
cmake --build build-preview --target LeDigitPreview
./build-preview/LeDigitPreview_artefacts/Release/LeDigitPreview docs/ledigit-panel.png 1500 840
```

With a multi-configuration generator, pass `--config Release` when building; the executable is under the configuration subdirectory, for example `build-preview/LeDigitPreview_artefacts/Release/LeDigitPreview.exe` on Windows.

### Tests

`LeDigitTests` checks the program bank, algorithm table, feedback mapping, parameter round-tripping, XML state save and restore, and the audio engine: rendering at 48 kHz and 44.1 kHz, stereo and mono output, sustain pedal, pitch bend, program reloads, all-notes-off and panic handling.

```sh
ctest --preset linux-ninja --output-on-failure
```

## Development layout

```text
Assets/                 Embedded logo and Barlow Condensed typefaces
Source/                 Processor, parameters, presets, AMY-backed sound engine
Source/ui/              Custom controls, layout constants, look-and-feel
Tests/                  Preset and audio-engine tests
Tools/                  Off-screen interface renderer
Scripts/                Platform build helper scripts
docs/                   Manual, build guide, and panel image
third_party/amy/        Vendored AMY synthesiser source and licence
.github/workflows/      Linux, macOS, and Windows CI
```

All AMY calls are serialised through a process-wide mutex. Parameter automation and UI updates read lock-free atomics, MIDI events are processed in order at their sample positions within each audio block (at AMY's internal 256-frame render resolution), and the audio thread performs no file or UI access.

## Known limitations

- AMY keeps its synthesis state in process-wide globals. Multiple LeDigit instances in the same process (for example several plug-in instances in one host) are synchronised and will not crash, but they share one AMY engine: the most recently loaded program wins. Use one instance per process when you need independent sounds. See the [manual](docs/MANUAL.md#known-limitations).
- The 32 programs are built into the plug-in; edits are stored in the host session or preset rather than written back to a program slot. There is no external program import/export format.

## Licence and third-party notices

Project source is available under the [MIT licence](LICENSE). LeDigit bundles the AMY synthesiser (MIT) and the Barlow typefaces (SIL Open Font License 1.1). JUCE 9 is a build dependency and is not copied into this repository; it is dual-licensed under the AGPLv3 and the commercial JUCE 9 licence. See **[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)** for the full notices.
