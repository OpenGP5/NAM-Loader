<h1 align="center">NAM Loader</h1>

<p align="center"><b>Firmware for the Valeton GP-5 that plays Neural Amp Modeler captures.</b></p>

<p align="center">
  <a href="https://github.com/OpenGP5/NAM-Loader/releases/latest"><img alt="Version 1.7.0" src="https://img.shields.io/badge/version-1.7.0-3cc0c1?style=flat-square"></a>
  <a href="https://github.com/OpenGP5/OpenGP5"><img alt="Built on OpenGP5 1.2.0" src="https://img.shields.io/badge/built%20on-OpenGP5%201.2.0-5b6b7b?style=flat-square"></a>
  <a href="LICENSE"><img alt="Licence: MIT" src="https://img.shields.io/badge/licence-MIT-3ee8b5?style=flat-square"></a>
</p>

<p align="center">
  <a href="https://opengp5.github.io/docs/firmwares/nam-loader/"><b>User guide</b></a> ·
  <a href="https://github.com/OpenGP5/NAM-Loader/releases/latest"><b>Download</b></a> ·
  <a href="https://github.com/OpenGP5/NAM-Loader/issues">Report a problem</a>
</p>

---

NAM Loader runs [Neural Amp Modeler](https://github.com/sdatkinson/neural-amp-modeler) A2 captures on the pedal at 48 kHz.

- 30 captures, 12 cab IRs and 8 presets
- Each preset has a capture, a cab IR, input and output levels, a noise gate and a 3-band EQ. The capture and the IR are
  optional.
- The pedal runs the full A2-Lite network in fixed point, with 16-bit weights and a 32-bit signal. The difference from
  NAM's floating-point output is about -65 dB on guitar.

<p align="center"><img src="docs/screens.webp" alt="The pedal's screen: the PRESET page with the preset, capture and IR, the NAM page with the capture list, and the TONE page with knobs" width="820"></p>

> [!NOTE]
> Read [Before you flash](https://opengp5.github.io/docs/get-started/safety/) first. Installing NAM Loader erases the
> presets and files of the firmware it replaces. Make a backup first.

## Install

- **With [OpenGP5 Launchpad](https://github.com/OpenGP5/Launchpad):** open **Flash** and choose NAM Loader. Launchpad
  also loads captures and IRs onto the pedal.
- **From a release:** download `GP-5_nam-loader.bin` from [Releases](https://github.com/OpenGP5/NAM-Loader/releases/latest)
  and flash it with Launchpad (**Your own file**) or from the command line:
  ```bash
  python3 opengp5/tools/gp5tool.py flash GP-5_nam-loader.bin --sections all
  ```

Updating from an earlier version keeps captures, IRs and presets. Settings stored per capture before 1.6 are not used in
1.6 and later. Presets saved in 1.5 keep their settings.

## Controls

The screen has five tabs: **PRESET**, **FX**, **NAM**, **IR** and **TONE**.

- The active tab has a yellow background, and its page is shown below.
- The PRESET page shows the preset's name, and the capture and the IR below it. The text is grey when the preset is off.
- The TONE page shows each setting as a knob or a fader.

| Control | Function |
|---|---|
| **Turn PARA** | On the tabs: select a tab. In a list: select a row. In TONE or FX: select a setting. While a setting is being adjusted: change its value |
| **Push PARA** | On PRESET, NAM or IR: open the list. In a list: choose the item and return to the tabs. On TONE or FX: open the settings, then push a setting to adjust it. BACK returns to the tabs |
| **Hold PARA** | In the preset list: turn the highlighted preset on or off |
| **Foot switch** | Tap: play the next preset that is on |
| **Hold the foot switch** (0.5 s) | Bypass, with the tuner on the screen. Press the foot switch or PARA to end it |
| **Turn PARA in the tuner** | Right: guitar audible (THRU). Left: muted (MUTE) |
| **Volume knob** | Output level |

### Presets

- One of the 8 presets is always active. Changes made on the pedal or in Launchpad are saved to it after 2 seconds.
- A capture can be used in several presets, with different IRs and settings.
- Presets are named Preset 1 to Preset 8. They can be renamed in Launchpad.
- Each preset is **on** or **off**. The foot switch steps through the presets that are on. Choosing a capture or an IR
  turns a preset on. To change it on the pedal, open the preset list, select the preset and hold PARA. In Launchpad, use
  **Enable preset**. The PRESET page shows `P3 ON` or `P3 OFF` for preset 3.
- A preset without a capture passes the guitar through its gate, IR, EQ and levels.
- The active preset is restored at power-on.
- Lists close after 5 seconds without input.

### FX: compressor and overdrive

Two effects before the capture, saved in each preset and off by default. They are not in the released 1.7.0.

- **Compressor**, after the LA-2A: COMP (on or off), REDUCT (peak reduction), GAIN (0 to +24 dB), MODE (COMP or LIMIT).
- **Overdrive**, after the TS9: TS9 (on or off), DRIVE, TONE, LEVEL.
- The noise gate listens to the guitar before the effects. Bypass and the tuner don't use them.
- If the processor runs out of time, the effects turn off and the header shows `FX OFF: CPU`. Changing one of their
  settings or the capture turns them on again.

### Bypass and tuner

Bypass shows the tuner. The guitar passes through the bypass's own input level, gate, EQ and output level, without a
capture or an IR. These are set on Launchpad's Tones page and are neutral by default. The THRU or MUTE setting is saved.

## Captures and IRs

<p align="center"><img src="docs/launchpad-tones.webp" alt="OpenGP5 Launchpad's Tones page" width="820"></p>

Load them on [Launchpad's Tones page](https://opengp5.github.io/docs/launchpad/tones/). Drop a `.nam` file or a cab IR
(`.wav`) on the page to write it to a free slot, or on a slot to replace its contents. Then choose it for a preset.

- **Captures** must be in the A2 format. NAM Loader runs the A2-Lite part. A1 captures are not supported.
- **Calibrate** (on by default) sets the input gain from the capture's recorded input level. The pedal's input is
  +7.1 dBu at full scale.
- **Normalize** (on by default) sets captures to the same loudness. It changes the output gain, not the network.
- **Cab IRs** are for captures without a speaker cabinet. Length: 1,024 samples at 48 kHz (21 ms). Launchpad resamples
  and trims `.wav` files. The IR turns off if the processor runs out of time.

## Version history

| Version | Changes |
|---|---|
| 1.7.0 | Four tabs: PRESET, NAM, IR (formerly CAB) and TONE. TONE opens with a press of PARA on its tab. PRESET page: the preset's name, with the capture and the IR below it. TONE page: knobs and a fader. Tabs and TONE page contributed by scottvincent. Levels show one decimal place. Removed: the input meter |
| 1.6.0 | The active sound is always one of the 8 presets, and changes are saved to it. Presets can be turned on and off. Presets without a capture. IRs belong to presets. Separate gate, EQ and levels for bypass. Mute in the tuner. Fixed: late audio blocks. Removed: the built-in demo capture. Requires OpenGP5 1.2 |
| 1.5.0 | 8 presets with capture, IR and tone. The foot switch steps through presets. Hold it for bypass and the tuner. Requires OpenGP5 1.1 |
| 1.4.0 | USB audio. Input and output levels for each capture. Cab IRs no longer change the loudness. Requires OpenGP5 1.0 |
| 1.3.1 | Launchpad can select the active capture |
| 1.3.0 | 30 captures and 12 IRs, selected separately. NAM and CAB pages |
| 1.2.0 | Noise gate and 3-band EQ for each capture |
| 1.1.0 | Cab IRs, 48 kHz, Calibrate and Normalize |
| 1.0.0 | First release, with 12 capture slots |

Captures loaded before 1.1 do not have Calibrate and Normalize applied. Load them again in Launchpad to apply them.

## Build from source

Requires Python 3, and Docker Desktop on macOS or the 32-bit C library on Linux and WSL. See
[Set up your computer](https://opengp5.github.io/docs/platform/setup/).

```bash
git clone --recursive https://github.com/OpenGP5/NAM-Loader.git
cd NAM-Loader
opengp5/release/setup-toolchain.sh      # once: installs both compilers
./build.sh                              # -> build/GP-5_nam-loader.bin
python3 opengp5/tools/gp5tool.py flash build/GP-5_nam-loader.bin --sections all
```

To convert a capture on the command line:

```bash
python3 tools/a2r_export.py capture.nam synth capture.a2r --name "My amp"
```

`synth` selects a generated calibration signal (`tools/calib_synth.py`), used to find the range of each layer.

## Source files

The DSP runs the first layers of the network. The control processor, at 320 MHz, runs the remaining layers, the output and
the cab IR.

| File | Contents |
|---|---|
| `kernel/a2r.c`, `a2r.h` | The A2-Lite network in fixed point with a 32-bit residual stream; builds for the control processor, the DSP and the computer |
| `kernel/a2r_blob.c`, `a2r_blob.h` | The capture file format: the quantized weights, their scales and the name |
| `split.h` | Where the model is split, the sizes of the capture and IR banks, and the audio link's words |
| `pack24.h` | The DSP's results packed as 24-bit block floating point, so they fit the audio link at 48 kHz |
| `nds32/a2.c` | The control processor's layers, the output and the cab IR; the capture and IR banks, and switching between them |
| `nds32/firmware.c` | The controls, the screen and the presets |
| `dsp/firmware.h` | The DSP's layers, the bypass and the dry signal |
| `dsp/fx.h` | The compressor and the overdrive before the model, in float |
| `tone.h` | The noise gate and the 3-band EQ, in fixed point |
| `cab/cabq.h` | The cab IR: a fixed-point partitioned FFT convolver |
| `firmware.json`, `params.h` | The manifest and the parameters: cab IR, taps, gate, bass, mid, treble, the IR chosen, the capture playing, output and input level |
| `tools/a2r_export.py` | Converts a `.nam` file into a capture file, with Calibrate and Normalize (`--no-calibration`, `--no-level`); needs numpy and soundfile |
| `tools/make_cab.py` | Converts a `.wav` IR into a cab file (the older float format, which the pedal still plays); needs numpy, soundfile and scipy |
| `opengp5/` | The platform, a git submodule pinned to a tested release (1.2.0) |

## Licence

MIT (`LICENSE`).

Not affiliated with or endorsed by Valeton or the Neural Amp Modeler project. "Valeton" and "GP-5" are Valeton's
trademarks.
