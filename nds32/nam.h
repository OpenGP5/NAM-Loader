/* The capture bank and switching (a2.c), for the controls and the screen (firmware.c, ui.c). Main loop only. */
#ifndef NAM_H
#define NAM_H
#include "../split.h"
extern volatile uint32_t nam_bypass, nam_blocks, nam_lost, nam_dsp_cycles, nam_cycles, nam_worst;
void nam_start(int slot);              /* start on this slot (-1 or an empty one: no capture) */
int nam_poll(void);                    /* every 10 ms; returns the slot a new capture landed in, else -2 */
void nam_select(int slot);             /* switch to a slot (-1: none, the guitar straight through); the same one: loaded again */
int nam_slot_ok(int i);                /* slot i holds a good capture */
const char *nam_slot_name(int i);
int nam_current(void);                 /* the slot playing, -1 = none */
uint32_t nam_current_crc(void);        /* its checksum (0: none) */
const char *nam_name(void);            /* the capture playing ("" none) */
int nam_busy(void);                    /* switching */
unsigned nam_progress(void);           /* 0..255 through a switch */
unsigned nam_take_peak(void);          /* the largest input sample since the last call, 0..2^31 */
int nam_ir_ok(int i);                  /* IR i (0..NAM_IRS-1, file "cab-NN") is there */
const char *nam_ir_name(int i);        /* its name ("IR NN" when it has none) */
void nam_ir_select(int i);             /* the IR to play (-1: none); main loop */
int nam_ir_current(void);              /* the IR chosen (-1: none) */
void nam_cab(int on);                  /* the cab IR on / off (live setting 0) */
int nam_cab_is_on(void);
void nam_cab_limit(unsigned taps);     /* at most this many taps of the IR file, 0 = all (live setting 1) */
unsigned nam_cab_get_limit(void);
unsigned nam_cab_len(void);            /* taps in use, 0 = no IR file */
void nam_tone(uint8_t gate, uint8_t bass, uint8_t mid, uint8_t treble);
/* 1.6: the bypass sound (the guitar through its own gate, EQ and levels, while the tuner listens): on 0 the preset,
 * 1 the bypass sound, 2 muted (the tuner still listens); and its settings: as nam_tone / nam_out_level, input_steps =
 * its input level minus the preset's, in 0.5 dB steps */
void nam_bypass_sound(int on);
int nam_bypass_playing(void);
int nam_fx_over(void);                 /* the effects before the model (dsp/fx.h) were switched off for lack of time */
void nam_bypass_tone(uint8_t gate, uint8_t bass, uint8_t mid, uint8_t treble, uint8_t output, int input_steps);
void nam_out_level(uint8_t v);         /* the output level after the EQ: 0..48 = -12..+12 dB in 0.5 dB steps (1.4), main loop */   /* the gate and EQ (../tone.h), main loop */
#define NAM_GATE_MAX 61u                /* gate: 0 off, 1..61 = -90..-30 dBFS (tone.h) */
#define NAM_EQ_MAX 24u                  /* bass / mid / treble: 0..24 = -12..+12 dB */
#define NAM_EQ_FLAT 12u
#endif
