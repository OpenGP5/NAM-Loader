<h1 align="center">NAM Loader</h1>

<p align="center"><b>Neural Amp Modeler captures on the Valeton GP-5, in 8 presets with a cab IR, noise gate and EQ each.</b></p>

<p align="center">
  <a href="https://github.com/OpenGP5/NAM-Loader/releases/latest"><img alt="Version 1.6.0" src="https://img.shields.io/badge/version-1.6.0-3cc0c1?style=flat-square"></a>
  <a href="https://github.com/OpenGP5/OpenGP5"><img alt="Built on OpenGP5 1.2.0" src="https://img.shields.io/badge/built%20on-OpenGP5%201.2.0-5b6b7b?style=flat-square"></a>
  <a href="LICENSE"><img alt="Licence: MIT" src="https://img.shields.io/badge/licence-MIT-3ee8b5?style=flat-square"></a>
</p>

<p align="center">
  <a href="https://opengp5.github.io/docs/firmwares/nam-loader/"><b>User guide</b></a> ·
  <a href="https://github.com/OpenGP5/NAM-Loader/releases/latest"><b>Download</b></a> ·
  <a href="https://github.com/OpenGP5/NAM-Loader/issues">Report a problem</a>
</p>

---

NAM Loader plays [Neural Amp Modeler](https://github.com/sdatkinson/neural-amp-modeler) A2 captures on the pedal
itself, at 48 kHz, the rate captures are trained at. It holds **30 captures**, **12 cab IRs** and **8 presets**. A
preset is a capture (or none), a cab IR (or none), and its own input and output level, noise gate and 3-band EQ.

The pedal runs the capture's own network, every layer and every weight, unchanged. It's computed in fixed point
(16-bit weights, a 32-bit signal through the network), because the pedal's processors are too slow at floating
point to run it in real time. The result is about 65 dB from NAM's own floating-point output on guitar.

<p align="center"><img src="docs/screens.webp" alt="The pedal's screen: the capture Crunch playing (slot 1 of 30), and the TONE page with input, gate, bass and mid" width="640"></p>

> [!NOTE]
> **Before you flash.** Flashing custom firmware can go wrong. Read
> [Before you flash](https://opengp5.github.io/docs/get-started/safety/) first. Installing NAM Loader over another
> firmware wipes that firmware's presets and files: back them up first.

## Install

- **With [OpenGP5 Launchpad](https://github.com/OpenGP5/Launchpad):** it comes with NAM Loader. Open **Flash**,
  choose NAM Loader, and flash. Launchpad is also how you put captures and IRs on the pedal.
- **From a release:** download `GP-5_nam-loader.bin` (up to 1.3.1: `GP-5_nam-player.bin`) from [Releases](https://github.com/OpenGP5/NAM-Loader/releases/latest)
  and flash it with Launchpad (**Your own file**) or from the command line:
  ```bash
  python3 opengp5/tools/gp5tool.py flash GP-5_nam-loader.bin --sections all
  ```

Updating from an earlier NAM Loader keeps your captures, IRs and presets. From 1.6 the sound is always a preset, so
settings kept per capture before 1.6 aren't used: a preset saved in 1.5 keeps its own.

## Controls

The screen has four header tabs: **PRESET**, **NAM**, **IR** and **TONE**. The selected tab's page is already visible;
turn PARA to move through tabs and pages together. NAM and IR show their bank previews with the current item marked
but not highlighted. Push PARA on PRESET, NAM or IR to enter its bank with the selection highlighted, or on TONE to
open its settings. Choosing an item from a bank returns to the tabs. The active tab has a yellow background. Inactive
tabs use yellow text when the current preset is on, a NAM or IR is selected, or the preset's TONE differs from neutral.

| Control | Does |
|---|---|
| **Turn PARA** | In the tabs: move between PRESET, NAM, IR and TONE; the page display follows. On a focused page: return to tabs and move. In a list or TONE: move through rows |
| **Push PARA** | On PRESET, NAM or IR: open its bank. In a bank: choose the highlighted item and return to tabs. On TONE: open settings; BACK returns to tabs; push a setting to toggle adjustment |
| **Hold PARA** | In the preset bank: turn the highlighted preset on or off |
| **Foot switch** | Tap: the next preset that is on |
| **Hold the foot switch** (0.5 s) | Bypass, with the tuner on the screen; press the foot switch or PARA to end it |
| **Turn PARA in the tuner** | Right: hear the guitar (THRU). Left: muted, to tune quietly |
| **Volume knob** | Output level |

### Presets

There are 8 presets, and the sound is always one of them. Each has a capture or none, an IR or none, and its own
gate, EQ and levels, so one capture can be in several presets with different IRs or settings. Whatever you change, on
the pedal or in Launchpad, goes into the preset playing and is saved 2 seconds later.

Presets are called Preset 1 to Preset 8 until you rename one in Launchpad.

A preset is **on** or **off**. A tap of the foot switch plays the next preset that is on. They all start off; choosing
a capture or an IR for one turns it on. You can also turn one on or off yourself: on the PRESET page push PARA, turn
to it and hold PARA, or use the switch in Launchpad. `P3 off` in the header means P3 isn't in the foot switch's round.

A preset with **no capture** plays your guitar straight through its gate, IR, EQ and levels. Use one as a tuner and
gate preset, or with only an IR when your amp sound comes from somewhere else in your chain.

While bypassed, the pedal shows its tuner and plays your guitar through the bypass's own input level, gate, EQ and
output level (no capture, no IR), set on Launchpad's Tones page. They start neutral. To tune quietly, turn PARA to the
left while the tuner shows (MUTE under TUNER); to the right to hear the guitar again (THRU). The pedal remembers it.

While you browse a list, the sound keeps playing; after 5 seconds without turning, the list closes. The pedal
remembers which preset was playing when you power it off.

## Captures and IRs

<p align="center"><img src="docs/launchpad-tones.webp" alt="OpenGP5 Launchpad's Tones page" width="820"></p>

Use [Launchpad's Tones page](https://opengp5.github.io/docs/launchpad/tones/): drop a `.nam` file and it's converted
and written into a slot. Drop it onto a slot in the list to put it exactly there, replacing what's in it. Cab IRs
(`.wav`) go in the same way. Then choose them for a preset.

- **Captures** must be **A2** (NAM Loader runs their A2-Lite part). Older A1 captures can't be played.
- **Calibrate** (optional, on by default): a capture that records its input level gets matching input gain, so
  it's driven as hard as the original gear. The pedal's input is +7.1 dBu at full scale.
- **Normalize** (optional, on by default): every capture is set to the same loudness. Without it, captures can
  differ by 30 dB or more. Only the capture's input and output gain change, never the network.
- **Cab IRs** add a speaker cabinet to a capture of an amp alone (a "DI" capture). Each is 1,024 samples at 48 kHz
  (21 ms); Launchpad resamples and trims any `.wav`. If the processor ever runs short of time, the IR switches
  itself off rather than interrupting the sound.

## What's new

| Version | Changes |
|---|---|
| 1.6.0 | The sound is always one of the 8 presets, and changes are saved into it; presets are on or off, and the foot switch steps through the ones that are on; a preset can have no capture (the guitar through the gate, IR, EQ and levels); IRs belong to presets, not captures; bypass has its own gate, EQ and levels, and turning PARA in the tuner mutes it or not; presets are named Preset 1 to Preset 8 until you rename them; the volume is no longer on the screen (the knob shows it); steadier timing on the DSP (no late blocks, which could glitch now and then, also while turning VOL or changing settings from Launchpad); the built-in demo capture is gone. Needs OpenGP5 1.2 |
| 1.5.0 | On OpenGP5 1.1: 8 presets (capture, IR and tone), a tap of the foot switch steps through them; hold it to bypass, with the tuner shown and the guitar dry or muted |
| 1.4.0 | On OpenGP5 1.0: USB audio (record and play through the pedal); an input and an output level for each capture; IRs as loud as captures without one (Launchpad 0.4.0) |
| 1.3.1 | Launchpad can switch the capture playing (*Play on the pedal*) |
| 1.3.0 | 30 captures and 12 IRs, chosen independently; the NAM and CAB pages |
| 1.2.0 | A noise gate and a 3-band EQ for each capture |
| 1.1.0 | Cab IRs, 48 kHz, Calibrate and Normalize |
| 1.0.0 | First release: 12 capture slots |

Captures added before 1.1 don't have Calibrate and Normalize applied: send them again from Launchpad to get them.

## Build from source

You need what [OpenGP5 needs](https://opengp5.github.io/docs/platform/setup/): Python 3, and Docker Desktop on
macOS or the 32-bit C library on Linux and WSL.

```bash
git clone --recursive https://github.com/OpenGP5/NAM-Loader.git
cd NAM-Loader
opengp5/release/setup-toolchain.sh      # once: the two compilers, into opengp5/fw-build/
./build.sh                              # -> build/GP-5_nam-loader.bin
python3 opengp5/tools/gp5tool.py flash build/GP-5_nam-loader.bin --sections all
```

To make a capture file on the command line (Launchpad does the same):

```bash
python3 tools/a2r_export.py capture.nam synth capture.a2r --name "My amp"
```

`synth` is a made-up calibration signal (`tools/calib_synth.py`) used to find each layer's range, in place of
NAM's own input recording.

## How it's made

The model is split across both of the pedal's processors: the DSP runs the first layers, the control processor
(at 320 MHz) the rest, the output and the cab IR.

| File | What |
|---|---|
| `kernel/a2r.c`, `a2r.h` | The A2-Lite network in fixed point with a 32-bit residual stream; builds for the control processor, the DSP and the computer |
| `kernel/a2r_blob.c`, `a2r_blob.h` | The capture file format: the quantized weights, their scales and the name |
| `split.h` | Where the model is split, the sizes of the capture and IR banks, and the audio link's words |
| `pack24.h` | The DSP's results packed as 24-bit block floating point, so they fit the audio link at 48 kHz |
| `nds32/a2.c` | The control processor's layers, the output and the cab IR; the capture and IR banks, and switching between them |
| `nds32/firmware.c` | The controls, the screen (NAM and CAB pages, the lists, TONE), and each capture's gate, EQ and IR |
| `dsp/firmware.h` | The DSP's layers, the bypass and the dry signal |
| `tone.h` | The noise gate and the 3-band EQ, in fixed point |
| `cab/cabq.h` | The cab IR: a fixed-point partitioned FFT convolver |
| `firmware.json`, `params.h` | Who it is (OpenGP5 1.0) and its parameters: cab IR, taps, gate, bass, mid, treble, the IR chosen, the capture playing, output and input level |
| `tools/a2r_export.py` | Converts a `.nam` file into a capture file, with Calibrate and Normalize (`--no-calibration`, `--no-level`); needs numpy and soundfile |
| `tools/make_cab.py` | Converts a `.wav` IR into a cab file (the older float format, which the pedal still plays); needs numpy, soundfile and scipy |
| `opengp5/` | The platform, a git submodule pinned to a tested release (1.2.0) |

## Licence

MIT (`LICENSE`).

Not affiliated with or endorsed by Valeton or the Neural Amp Modeler project. "Valeton" and "GP-5" are Valeton's
trademarks, used only to say which pedal this runs on.
