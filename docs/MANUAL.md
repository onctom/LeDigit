# LeDigit user manual

LeDigit is a polyphonic **four-operator FM sound module**. Each of its 16 voices has four sine-based operators that can modulate one another through eight selectable routings, with feedback on a dedicated operator. Per-operator envelopes, global chorus, echo and reverb, and a master level and limiter shape the final stereo sound.

This manual covers the panel, the sound parameters, the eight algorithms, the 32 built-in programs, MIDI behaviour and host integration.

## Signal flow

```text
MIDI notes / pitch bend / sustain
              │
              ▼
     ┌──────────────────────────────┐
     │  16-voice, 4-operator engine │  ◄── per-operator ratio, level, ADSR
     │  algorithm routing + feedback│  ◄── algorithm selector, feedback
     └──────────────┬───────────────┘
                    ▼
        chorus ──► echo ──► reverb      ◄── global effect depth controls
                    ▼
           master level + soft limiter
                    ▼
             stereo audio output
```

The engine renders at **48 kHz** in 256-frame blocks and is resampled to the host sample rate with a streaming Catmull-Rom interpolator, so LeDigit works at 44.1 kHz, 48 kHz, 96 kHz and other host rates. Hosts with a mono output bus receive a mono sum of the stereo engine.

---

## The panel at a glance

The interface is one rack-style front plate divided into four areas:

1. **Header** — LeDigit wordmark, model line, amber LCD, power switch, PWR/SIG lamps, engine status, and the oncTom mark.
2. **Program bay** (left) — bank buttons A–D, the active bank name, eight program slots, PREV/NEXT buttons, and an engine summary plate.
3. **Global strip** (top) — algorithm knob, live signal-flow diagram, feedback, chorus, echo, reverb and master.
4. **Operator cards** (bottom) — four identical cards for OP 1 to OP 4, each with a role caption, six knobs and an envelope screen.

The panel is resizable. It opens at 1040 × 582 pixels and scales smoothly up to 2400 × 1344 and down to 960 × 538 while keeping its 1500:840 aspect ratio. Drag the bottom-right corner grip to resize.

---

## Header, LCD and power

### Amber LCD

The backlit display is the main status readout:

| Position | Content | Example |
| --- | --- | --- |
| Left of top row | Program slot | `A1` |
| Centre of top row | Program title | `Glass Horizon` |
| Right of top row | Algorithm number and name | `01 DUAL STACK` |
| Left of bottom row | Bank name | `KEYS & BELLS` |
| Centre of bottom row | Algorithm formula | `OP2(OP1) + OP4(OP3)` |
| Right of bottom row | Active notes | `VOICES 00` |
| Far right of bottom row | Stored / edited state | `PRESET` or `EDIT` |

- **PRESET** means every sound parameter still matches the stored factory program for the selected slot.
- **EDIT** lights up as soon as any sound parameter differs from the stored program. Moving a knob and returning it exactly to its stored value restores PRESET.
- **VOICES** counts the notes currently held by the engine, including notes held by the sustain pedal. It shows `00` when no notes are held.

When the power switch is off, the display shows **STANDBY** instead of program information.

### Power switch and lamps

- **POWER** — press the square illuminated button below the power symbol to toggle the instrument on or off. The button is lit amber when powered.
- **PWR** — amber lamp, lit while LeDigit is powered.
- **SIG** — signal activity lamp. It brightens with the output level after the master gain and decays smoothly when notes stop.
- The caption under the lamps reads **ENGINE ACTIVE** while the audio engine is prepared and running, **ENGINE IDLE** when it is not running (for example before the host starts playback), and **POWER OFF** in standby.

Turning LeDigit **off**:

- silences the audio output immediately;
- ignores all incoming MIDI notes and controllers;
- clears held notes, the sustain state and pitch bend when the switch is turned off (a panic is sent to the engine);
- leaves the engine render clock running so effects and timing stay consistent, and still accepts parameter edits from the panel.

Turning LeDigit **on** again resumes normal audio output and MIDI response. Notes that were held when power was switched off are not re-triggered; play them again after powering on. The power switch is a panel control and is not stored as part of the host session state.

The "AUDIO / 48 kHz" caption next to the oncTom mark refers to the engine's internal render rate. LeDigit adapts to any host rate by resampling.

---

## Program bay

LeDigit contains **32 original programs** arranged in **4 banks of 8 slots**.

### Bank buttons

The four buttons **A**, **B**, **C** and **D** select a bank. Pressing a bank button immediately loads the **first program of that bank** (A1, B1, C1 or D1). The active bank button is highlighted amber, and the bank name appears below the buttons.

### Program slots

The eight buttons below the bank name list the programs of the current bank. Each button shows the slot code (for example `A5`) in a small badge and the program title next to it. The active program is highlighted amber. Clicking any slot loads that program.

### PREV and NEXT

**PREV** and **NEXT** step backward and forward through all 32 programs in order:

```text
A1 … A8 → B1 … B8 → C1 … C8 → D1 … D8 → A1 …
```

The navigation wraps around: NEXT on D8 loads A1, and PREV on A1 loads D8. The bank name, slot list, LCD, knobs and envelope screens all follow the newly loaded program.

### What loading a program does

Loading a program writes all of its sound parameters — algorithm, feedback, effects, master, and every operator parameter — into the automatable parameters and notifies the host. The audio engine reloads the complete patch, ends any sounding notes, and resets pitch bend to the centre.

Programs are **read-only factory slots**. Editing knobs changes the live sound and switches the LCD to EDIT, but does not overwrite the stored program. Your edits are saved with the host session or plug-in preset; reloading the same program slot from the panel discards those edits and restores the original sound.

The 32 programs are also exposed through the host's program list (`A1 Glass Horizon` … `D8 Glass Rain`). Selecting a program through the host uses the same full loading path as clicking a slot.

---

## Global strip

The strip across the top of the panel holds the algorithm and effect controls. All six knobs are rotary controls: drag around the knob (or use the mouse wheel) to change the value. A value bubble appears while dragging.

### ALGORITHM

The **ALGORITHM** knob selects one of the eight routings. The label below the knob reads `ALG 01` … `ALG 08`, while the LCD shows the algorithm's number and name (`01 DUAL STACK`), formula and a short description in its place.

Changing the algorithm immediately re-routes the operators without reloading the program. The signal-flow diagram and the role captions on the operator cards update at the same time.

### SIGNAL FLOW diagram

The recessed diagram between ALGORITHM and FEEDBACK always reflects the current algorithm:

- **Numbered circles** are operators `1` to `4`.
- **Carrier operators** are drawn with a warm amber outline and feed a vertical summing bus on the right, which becomes the `OUT` arrow.
- **Modulator operators** are neutral grey and connect to the inputs of the operators they modulate.
- **The feedback operator** has an amber loop above it. Its operator card is labelled `MOD / FB` or `CARRIER / FB`; other cards read `MODULATOR` or `CARRIER`.

### FEEDBACK

Feedback re-injects an operator's output into its own phase input, adding harmonics and edge. The knob runs from 0 % (no feedback) to 100 %. The displayed percentage is mapped to AMY's feedback coefficient with a gentle power curve (`0.0005 + 0.0995 × p^1.7`, and exactly zero at 0 %) so that low values stay subtle and high values grow progressively richer.

Which operator receives feedback depends on the algorithm, as listed in the [algorithm table](#algorithms).

### CHORUS, ECHO and REVERB

These three knobs set the global effect depth from 0 % (off / fully dry) to 100 %. Each control scales the depth of its effect in the global AMY effects chain:

- **CHORUS** — a modulated short delay that thickens and widens the sound.
- **ECHO** — a stereo echo with delayed repeats; the knob sets its depth.
- **REVERB** — a room/hall-style reverb tail; the knob sets its depth.

The three effects are shared by all notes and update live while notes sound. The longest release times (up to 8 s) plus reverb tails explain the plug-in's reported 8-second tail length.

### MASTER

**MASTER** sets the final output level from 0 % (silent) to 100 %. Internally the knob is mapped to gain = `1.8 × level^1.4` and smoothed over roughly 15 milliseconds so level changes do not click. A soft-knee limiter above 0.85 tapers peaks smoothly and keeps the output within ±1.0 even at maximum level.

---

## Operator cards

LeDigit has four operators, **OP 1** through **OP 4**, each with its own card. Every card has the same layout:

- the operator number and its current **role caption** (`CARRIER`, `MODULATOR`, `MOD / FB` or `CARRIER / FB`) in the header;
- two rows of three knobs, with the parameter name above the value readout;
- an **ENVELOPE** screen at the bottom showing the operator's ADSR shape.

### RATIO

Frequency multiplier relative to the played note:

- Range: **0.25x – 16.0x** with a slightly logarithmic response that places `1.00x` near the middle of the travel.
- Display: two decimals below 10x (`2.00x`), one decimal from 10x upward (`12.5x`).
- Integer ratios (`1.00x`, `2.00x`, `3.00x`, `4.00x` …) produce harmonically related sidebands and therefore pitched, musical FM tones. Fractional ratios (`1.50x`, `3.50x` …) and sub-audio ratios (`0.50x`) are useful for metallic, bell-like or noise-like textures.
- On a **carrier**, the ratio sets the fundamental pitch relative to the played note. A carrier at `0.50x` sounds an octave below the note; `2.00x` sounds an octave above.
- On a **modulator**, the ratio sets the spacing of the sidebands around the carrier and is the main control for brightness and timbre.

### LEVEL

Output level of the operator from **0 % to 100 %**.

- For a **carrier**, this is its contribution to the final mix.
- For a **modulator**, this is the modulation index: higher levels create more and stronger sidebands, making the sound brighter and more complex. At 0 % the modulator has no effect on its target.
- Setting a carrier to 0 % silences that branch. Odd low levels on a carrier are useful for blending a subtle layer, especially in multi-carrier algorithms.

Level changes apply immediately without retriggering the envelope.

### ATTACK, DECAY, SUSTAIN and RELEASE

Each operator has its own amplitude envelope, applied independently of the others. The envelope runs from note-on until the note is released.

| Parameter | Range | Behaviour |
| --- | --- | --- |
| **ATTACK** | 0.5 ms – 8000 ms | Time for the envelope to rise from zero to full level after note-on. |
| **DECAY** | 0.5 ms – 8000 ms | Time to fall from full level to the sustain level. |
| **SUSTAIN** | 0 % – 100 % | Level held while the key remains down after the decay stage. |
| **RELEASE** | 0.5 ms – 8000 ms | Time to fade from the current level to zero after note-off or sustain-pedal release. |

Timing notes:

- The three time controls use a **logarithmic** range so short attacks and decays are easy to dial in. Readouts adapt their precision: tenths of a millisecond below 10 ms, whole milliseconds from 10 ms to under 1 s, and seconds with two decimals from 1 s upward (`8.00 s` at maximum).
- Envelopes run per note and per operator. A carrier with a short decay and low sustain gives a plucked or percussive sound even with a long modulator decay; a long carrier release lets the tone ring out after note-off.
- Envelope edits are sent to the engine live and can shape notes that are already sounding; new notes always start with the current envelope settings.
- Because a modulator's envelope determines how its modulation index evolves over time, decaying modulators are the classic way to get a bright attack that mellows into a warmer sustain.

### ENVELOPE screen

The small screen at the bottom of each card plots the operator's amplitude envelope from left to right:

1. the **attack** rise,
2. the **decay** fall to the **sustain** level,
3. the flat sustain portion while the note is held,
4. the **release** fall to zero.

The horizontal axis is scaled to make the shape readable even for very short or very long envelopes, so the drawing is a guide to the relative stage lengths and levels rather than a millisecond-accurate plot. The screen redraws as soon as a time or sustain knob moves.

---

## Algorithms

Each algorithm defines how the four operators are connected, which operators are carriers that reach the output, and which single operator receives feedback. The **formula** uses a compact notation: `OP2(OP1)` means OP1 modulates OP2, and `+` means signals are summed.

| # | Name | Formula | Feedback operator | Description |
| --- | --- | --- | --- | --- |
| 01 | DUAL STACK | `OP2(OP1) + OP4(OP3)` | OP1 | Two parallel two-operator stacks. Balanced and predictable; good all-round starting point. |
| 02 | TWIN FOLD | `OP2(OP1) + OP4(OP3)` | OP3 | Two stacked pairs with feedback on the second pair's modulator. Brighter, more biting edge. |
| 03 | PYRAMID | `OP1 + OP4(OP3(OP2))` | OP2 | A three-operator tower beside an independent carrier. OP1 adds a clean layer while OP2 → OP3 → OP4 builds a complex tone. |
| 04 | CROWN | `OP4(OP2(OP1) + OP3)` | OP3 | One carrier fed by a two-operator branch and a feedback operator. Dense, vocal or brass-like tones. |
| 05 | CONVERGE | `OP4(OP1 + OP2 + OP3)` | OP2 | Three modulators summed into a single carrier. Rich, bell-like or percussive spectra from one output branch. |
| 06 | BRANCH | `OP1 + OP3(OP2) + OP4` | OP2 | One modulated carrier plus two independent carriers. Great for layering a bright FM pair over pure tones. |
| 07 | FORK | `OP1 + OP3(OP2) + OP4(OP2)` | OP2 | One modulator drives two carriers alongside an independent carrier. Two carriers share the same modulation spectrum. |
| 08 | PARALLEL | `OP1 + OP2 + OP3 + OP4` | OP1 | Four carriers summed directly. Additive-style layering; feedback colours OP1 only. |

Role labels on the operator cards are derived from the same table. For example, in **03 PYRAMID** OP1 and OP4 are `CARRIER`, OP2 is `MOD / FB` and OP3 is `MODULATOR`.

---

## Factory programs

All 32 programs are original sounds designed for LeDigit's engine. The algorithm column shows which of the eight routings each program starts with; loading a program always loads its stored algorithm.

### Bank A — KEYS & BELLS

| Slot | Title | Algorithm |
| --- | --- | --- |
| A1 | Glass Horizon | 01 DUAL STACK |
| A2 | Velvet Tines | 02 TWIN FOLD |
| A3 | Winter Chimes | 04 CROWN |
| A4 | Rubber Marimba | 05 CONVERGE |
| A5 | Analog Brass | 03 PYRAMID |
| A6 | Hollow Reed | 06 BRANCH |
| A7 | Crystal Pluck | 07 FORK |
| A8 | Night Piano | 05 CONVERGE |

### Bank B — PADS & STRINGS

| Slot | Title | Algorithm |
| --- | --- | --- |
| B1 | Aurora Drift | 01 DUAL STACK |
| B2 | Slow Current | 03 PYRAMID |
| B3 | Cloud Cathedral | 04 CROWN |
| B4 | Warm Ember | 02 TWIN FOLD |
| B5 | Glass Choir | 04 CROWN |
| B6 | Tidal Bloom | 07 FORK |
| B7 | Soft Focus | 02 TWIN FOLD |
| B8 | Deep Space | 03 PYRAMID |

### Bank C — BASS & LEAD

| Slot | Title | Algorithm |
| --- | --- | --- |
| C1 | Sub Punch | 05 CONVERGE |
| C2 | Growl Bass | 03 PYRAMID |
| C3 | Metal Edge | 06 BRANCH |
| C4 | Fat Saw Bass | 07 FORK |
| C5 | Leader Line | 01 DUAL STACK |
| C6 | Whistle Lead | 05 CONVERGE |
| C7 | Resonant Sweep | 04 CROWN |
| C8 | Acid Wire | 06 BRANCH |

### Bank D — FX & PERCUSSION

| Slot | Title | Algorithm |
| --- | --- | --- |
| D1 | Laser Harp | 03 PYRAMID |
| D2 | Steel Drum | 05 CONVERGE |
| D3 | Robot Choir | 07 FORK |
| D4 | Bell Forest | 04 CROWN |
| D5 | Clangor | 06 BRANCH |
| D6 | Harmonic Rise | 03 PYRAMID |
| D7 | Distant Thunder | 01 DUAL STACK |
| D8 | Glass Rain | 02 TWIN FOLD |

---

## MIDI behaviour

LeDigit is an instrument plug-in. It receives MIDI from the host and produces no MIDI output; incoming MIDI is consumed.

| Message | Behaviour |
| --- | --- |
| Note On (velocity 1–127) | Starts a note with velocity-scaled level. Any MIDI channel is accepted. |
| Note On with velocity 0 / Note Off | Releases the note (or defers release while the sustain pedal is down). |
| Pitch Bend | Bends all sounding and future notes by up to ±2 semitones (the standard range of 8192 units maps to ±2/12 octave). |
| CC 64 — Sustain Pedal | Values 64–127 hold released notes until the pedal is lifted; values 0–63 release them. |
| CC 120 — All Sound Off | Ends all held and sustained notes and clears the sustain state. Released notes follow their operator release envelopes. |
| CC 123 — All Notes Off | Ends all held and sustained notes and clears the sustain state. Released notes follow their operator release envelopes. |
| All Notes Off / All Sound Off | Handled the same way as CC 120 / CC 123. |

Additional details:

- **Polyphony:** up to 16 notes sound at once. When more notes are requested, AMY reallocates voices from the oldest/released notes. The LCD voice counter reflects notes currently held (including pedal-held notes).
- **Timing:** MIDI events are processed in order and split at their sample position inside the host block. AMY renders internally in 256-frame blocks at 48 kHz, so an event's audible effect starts at the next internal render block — a timing resolution of about 5.3 ms, independent of the host block size.
- **Program loading:** clicking a program or receiving a host program change ends current notes and resets pitch bend to the centre.
- **Panic on power off:** switching the power switch off releases any sounding notes, clears the sustain state and resets pitch bend as described above (the output itself is muted immediately). The host's `reset()` call and the plug-in's state restore also request a panic.
- **Not mapped:** MIDI Program Change, aftertouch, polyphonic pressure, CC 1 modulation and other continuous controllers beyond CC 64/120/123 are not handled. Select programs from the panel or the host program list.
- **Velocity:** incoming velocity is scaled so even the quietest non-zero velocity remains audible (the engine clamps it to 0.01–1.0).

---

## Host integration

### Buses

LeDigit has a stereo output bus and no audio input. The main output layout may also be set to mono; the output is then the mono sum of the stereo engine and remains limited to ±1.0. Any extra output channels beyond the first two are silent.

### Programs and state

- The host sees **32 programs**, named `A1 Glass Horizon` through `D8 Glass Rain`.
- Loading a program through the host (`setCurrentProgram`) applies the full stored sound and notifies the host of every changed parameter.
- **Session state** stores the complete parameter state, including edits made after loading a program. Restoring a session restores the edited sound and the program slot, and panics the engine.
- The **power switch** and the momentary state of the sustain pedal are not part of the saved state; a restored instance starts powered on with the pedal up.
- The built-in programs cannot be overwritten and there is no file-based preset import/export.

### Automatable parameters

LeDigit exposes **31 parameters** through `AudioProcessorValueTreeState`:

| Parameter name | ID | Range / values |
| --- | --- | --- |
| Program | `program` | A1–D8 (32 choices) |
| Algorithm | `global.algorithm` | 01 DUAL STACK – 08 PARALLEL |
| Feedback | `global.feedback` | 0 – 100 % |
| Chorus | `fx.chorus` | 0 – 100 % |
| Echo | `fx.echo` | 0 – 100 % |
| Reverb | `fx.reverb` | 0 – 100 % |
| Master | `master` | 0 – 100 % |
| Operator N ratio | `opN.ratio` | 0.25x – 16.0x (`N` = 1…4) |
| Operator N level | `opN.level` | 0 – 100 % |
| Operator N attack | `opN.attack` | 0.5 ms – 8000 ms (logarithmic) |
| Operator N decay | `opN.decay` | 0.5 ms – 8000 ms (logarithmic) |
| Operator N sustain | `opN.sustain` | 0 – 100 % |
| Operator N release | `opN.release` | 0.5 ms – 8000 ms (logarithmic) |

Parameter names for the operator entries use the form "Operator 1 ratio", "Operator 1 level", and so on. Time parameters use custom logarithmic ranges and formatted text readouts; the host sees their real values in milliseconds.

Panel clicks on a program slot, bank button, PREV/NEXT or host program-list entry write all sound parameters and notify the host. The `program` parameter mirrors the selected slot for display and state recall; use the panel or the host program list to load a stored sound.

### Latency and tail

The engine renders ahead in 48 kHz blocks internally and does not report additional plug-in latency to the host. The reported tail length is **8.0 seconds**, covering the longest operator release times and reverb tails. Hosts can therefore let LeDigit's tail ring out after playback stops.

---

## Sound design tips

- **Start with a carrier and one modulator.** In DUAL STACK, set OP3's level to 0 % and focus on OP1 → OP2. Raise OP1's level to add brightness, raise its ratio for metallic sidebands, and lower OP2's sustain and decay time to get a plucked attack.
- **Use the envelope screens.** A modulator with a fast attack and decay but a low sustain produces a bright transient over a softer sustain; reversing that balance (slow attack on the modulator) creates a sound that opens up over time.
- **Feedback adds bite.** Modest feedback on the designated operator adds odd harmonics; near maximum it becomes buzzy or noisy. The diagram shows which operator responds.
- **Ratios below 1.00x** on carriers produce sub-octave tones; on modulators they produce dense, inharmonic spectra. **Higher integer ratios** add upper partials while remaining pitched.
- **Effects are global.** CHORUS widens pads, ECHO adds rhythmic space, and REVERB creates depth. Because they are applied after all 16 voices, changing them affects every sounding note at once.
- **Master and level interplay.** Lower MASTER when stacking several carriers at high levels; the soft-knee limiter prevents harsh clipping but will round off peaks above 0.85.

---

## Known limitations

- **Shared AMY engine within a process.** AMY keeps its synthesiser, voice and effect state in process-wide globals. LeDigit serialises every AMY call through a process-wide mutex with a reference count, so multiple instances in one process are safe from corruption and can be prepared and released independently. However, they share one AMY synthesiser: the most recently loaded program defines the active patch for all instances, and notes, panics and effect changes from one instance can affect the others. Use one LeDigit instance per process (for example a single instance in your host, or separate Standalone processes) when you need independent, isolated sounds.
- **Factory slots are read-only.** Edits live in the host session or plug-in state; there is no user bank or preset file format.
- **No MIDI Program Change.** Select programs with the panel buttons or the host program list.
- **Power state is panel-local.** The power switch resets to on when a session is reloaded.
- **Mono/stereo output only.** LeDigit is an instrument with no audio input and no auxiliary outputs.

---

## Quick troubleshooting

| Symptom | Things to check |
| --- | --- |
| No sound | Is the power switch on (LCD not showing STANDBY, PWR lit)? Is the MIDI track routed to LeDigit and armed/monitored? Is MASTER above 0 %? Are at least one carrier's level and a modulator/carrier path set above 0 %? |
| Notes stop suddenly | The algorithm may route all outputs through a single carrier; check carrier levels. Also check the host's polyphony and note-off handling, and make sure no other instance shares the process (see Known limitations). |
| Sound is too bright or harsh | Lower a modulator's LEVEL, reduce FEEDBACK, choose a darker algorithm such as 05 CONVERGE with gentle modulator levels, or shorten modulator decay/sustain. |
| LCD shows EDIT unexpectedly | Any parameter slightly different from the stored slot triggers EDIT. Reload the slot from the program list to return to the stored sound; the bank and slot highlight shows which program is loaded. |
| Pitch stays bent | Pitch bend is reset on program load, panic and power off. Send a centred pitch bend (value 8192) or reload the program. |
| Panel looks cut off | The editor is resizable with a fixed aspect ratio; enlarge the window or double-click its title bar. The minimum size is 960 × 538. |
