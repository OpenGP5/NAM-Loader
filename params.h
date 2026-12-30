/* NAM Loader's parameters (OpenGP5 1.0: platform/dsp/gp5_params.h). The ids are the ones Launchpad has used since
 * 1.1 (live settings 0..5); new ones go at the end.
 * From 1.6 the sound is a preset (the platform's, 8 of them): GATE..INPUT, IR, SLOT and ON are the preset playing's,
 * and a change to any of them is saved into it (nds32/firmware.c). Captures and IRs are only files in their banks.
 *   SLOT   the capture: 0 none (the guitar straight through the gate, IR, EQ and levels), 1..30 tone-NN
 *          (before 1.6, 0 was the built-in capture, which is gone)
 *   IR     0 none, 1..12 cab-NN
 *   GATE..TREBLE, OUTPUT, INPUT   the gate, the EQ (../tone.h), the output level (after the EQ, on the control
 *          processor) and the input level (before the model, on the DSP), in 0.5 dB steps for the levels
 *   ON     the foot switch steps through the presets that are on (1.6); a preset saved before 1.6 counts as on
 *   BYPASS what is heard while bypassed (the tuner is shown): the guitar or nothing (1.5)
 *   BGATE..BINPUT  the bypass sound's own gate, EQ and levels (1.6; as GATE..INPUT, kept for the pedal, not a preset):
 *          the guitar while bypassed goes through them, with no capture and no IR
 *   COMP..TLEVEL  the compressor and the overdrive before the model (dsp/fx.h), on the DSP; off by default, and in a
 *          preset saved without them. Not heard in bypass */
#define GP5_PARAMS(P, C)                                                                                         \
    C(CAB,    "Cab IR",    "Cab",  2, "Off|On", 1,          GP5_P_HIDDEN)                    /* the IR on / off */ \
    P(TAPS,   "IR length", "Cab",  0, 1024, 0, GP5_U_CUSTOM, GP5_P_HIDDEN)                    /* 0 = the whole file */ \
    P(GATE,   "Gate",      "Tone", 0, 61, 0, GP5_U_CUSTOM,   GP5_P_PRESET)                   /* 0 off, -90..-30 dBFS */ \
    P(BASS,   "Bass",      "Tone", 0, 24, 12, GP5_U_CUSTOM,  GP5_P_PRESET)                   /* -12..+12 dB */     \
    P(MID,    "Mid",       "Tone", 0, 24, 12, GP5_U_CUSTOM,  GP5_P_PRESET)                                         \
    P(TREBLE, "Treble",    "Tone", 0, 24, 12, GP5_U_CUSTOM,  GP5_P_PRESET)                                         \
    P(IR,     "IR",        "Cab",  0, 12, 0, GP5_U_CUSTOM,   GP5_P_PRESET)                   /* 0 none, 1..12: cab-NN */ \
    P(SLOT,   "Capture",   "Bank", 0, 30, 0, GP5_U_CUSTOM,   GP5_P_PRESET)                   /* 0 none, 1..30: tone-NN */ \
    P(OUTPUT, "Output",    "Tone", 0, 48, 24, GP5_U_CUSTOM,  GP5_P_PRESET)                   /* -12..+12 dB, 0.5 dB steps (1.4) */ \
    P(INPUT,  "Input",     "Tone", 0, 36, 24, GP5_U_CUSTOM,  GP5_P_DSP | GP5_P_PRESET)        /* -12..+6 dB, 0.5 dB steps, on the DSP (1.4) */ \
    C(BYPASS, "Bypass sound", "Foot", 2, "Guitar|Muted", 0, GP5_P_SAVE)                       /* while bypassed (1.5) */ \
    C(ON,     "On",        "Preset", 2, "Off|On", 0,        GP5_P_PRESET)                     /* in the foot switch's round (1.6) */ \
    P(BGATE,  "Bypass gate",   "Bypass", 0, 61, 0, GP5_U_CUSTOM,  GP5_P_SAVE)                  /* the bypass sound (1.6) */ \
    P(BBASS,  "Bypass bass",   "Bypass", 0, 24, 12, GP5_U_CUSTOM, GP5_P_SAVE)                                        \
    P(BMID,   "Bypass mid",    "Bypass", 0, 24, 12, GP5_U_CUSTOM, GP5_P_SAVE)                                        \
    P(BTREBLE,"Bypass treble", "Bypass", 0, 24, 12, GP5_U_CUSTOM, GP5_P_SAVE)                                        \
    P(BOUTPUT,"Bypass output", "Bypass", 0, 48, 24, GP5_U_CUSTOM, GP5_P_SAVE)                                        \
    P(BINPUT, "Bypass input",  "Bypass", 0, 36, 24, GP5_U_CUSTOM, GP5_P_SAVE)                                        \
    C(COMP,   "Comp",      "Compressor", 2, "Off|On", 0,           GP5_P_DSP | GP5_P_PRESET)                         \
    P(CREDUCT,"Comp reduction", "Compressor", 0, 100, 50, GP5_U_PERCENT, GP5_P_DSP | GP5_P_PRESET)                   \
    P(CGAIN,  "Comp gain", "Compressor", 0, 24, 6, GP5_U_CUSTOM,   GP5_P_DSP | GP5_P_PRESET)    /* 0..+24 dB */      \
    C(CMODE,  "Comp mode", "Compressor", 2, "Compress|Limit", 0,   GP5_P_DSP | GP5_P_PRESET)                         \
    C(TS,     "TS9",       "TS9", 2, "Off|On", 0,                  GP5_P_DSP | GP5_P_PRESET)                         \
    P(TDRIVE, "TS9 drive", "TS9", 0, 100, 20, GP5_U_PERCENT,       GP5_P_DSP | GP5_P_PRESET)                         \
    P(TTONE,  "TS9 tone",  "TS9", 0, 100, 50, GP5_U_PERCENT,       GP5_P_DSP | GP5_P_PRESET)                         \
    P(TLEVEL, "TS9 level", "TS9", 0, 100, 80, GP5_U_PERCENT,       GP5_P_DSP | GP5_P_PRESET)
