/* Two effects before the model, on the DSP: an optical-style compressor (after the LA-2A) and an overdrive (after the
 * TS9), in float. Off, they cost nothing and the input is untouched.
 *
 *   compressor  peak detector (15 ms), soft knee of 10 dB, about 3:1 (or 10:1, Limit); the gain is worked out every 16
 *               samples and ramped. Half of the reduction lets go in ~70 ms, the rest in up to seconds, slower the more
 *               and the longer it has compressed, as the optical cell does. Attack 10 ms.
 *   overdrive   the TS circuit: the bass below 720 Hz left out of the diodes, the clean signal added, the tone stage from
 *               its component values. The diodes' curve is a table (gain by the square root of the current), read for the
 *               drive in use from FX_ROWS curves worked out once. No oversampling: twice the rate costs three times as much.
 *
 * A setting changed glides to its new value (about 13 ms), so that turning a knob doesn't click. fx_param only notes the
 * value: the arithmetic is in fx_run, in RAM (from flash it would push the model's code out of the cache).
 *
 * fx.over: the firmware ran out of time with them on (firmware.h): both fade out until one of their settings changes. */
#ifndef NAM_FX_H
#define NAM_FX_H
#define FX_N     64                          /* a block */
#define FX_CTL   16
#define FX_TAB   256
#define FX_ROWS  21                          /* a curve every 5 % of drive */
#define FX_VOLTS 2.48f                       /* full scale (+7.1 dBu), peak volts */
#define FX_DT    ((float)FX_CTL / (float)GP5_SAMPLE_RATE)
#define FX_IMAX  (2.0f * FX_VOLTS / 4700.0f) /* the table's largest current */

#define FX_POS   ((float)(FX_ROWS - 1) / 100.0f)   /* drive 0..100 to a place among the rows */

static float fx_rows[FX_ROWS][FX_TAB + 2] GP5_LARGE_LAST, fx_las[FX_ROWS], fx_tab[FX_TAB + 2] GP5_LARGE_LAST, fx_x[FX_N] GP5_LARGE_LAST;
static struct {
    int comp_on, ts_on, over;
    float thr, slope, makeup, cmix, env, fast, slow, mem, g;             /* compressor; levels in dB */
    float thr_to, makeup_to, makeup_1, pos_to, tone_to, level_to;                  /* the settings; the ones in use glide to them */
    float pos, tone, level, ha, hz, la, lz, b0, b1, b2, a1, a2, s1, s2, tmix; /* overdrive */
    int tab_next;                            /* the next entry of fx_tab to work out for the drive in use */
} fx;

static inline float fx_log2(float x)
{
    union { float f; uint32_t u; } v = { x };
    float e = (float)((int)(v.u >> 23) - 127), m;
    v.u = (v.u & 0x7FFFFFu) | 0x3F800000u; m = v.f;
    return e + ((((-0.0821343f * m + 0.6455922f) * m - 2.1206601f) * m + 4.0700908f) * m - 2.5128886f);
}
static inline float fx_exp2(float x)
{
    union { uint32_t u; float f; } v;
    int i = (int)x;
    float f;
    if (x < (float)i) i--;
    f = x - (float)i;
    v.u = (uint32_t)(i + 127) << 23;
    return v.f * (1.0f + f * (0.6951786f + f * (0.2261107f + f * 0.0787106f)));
}

GP5_COLD static void fx_reset(void)          /* silence behind them */
{
    fx.env = 1e-6f; fx.fast = fx.slow = fx.mem = 0; fx.g = 1.0f; fx.cmix = fx.tmix = 0;
    fx.hz = fx.lz = fx.s1 = fx.s2 = 0;
}
static inline __attribute__((always_inline)) void fx_tone_coefs(void)
{   /* tone: 1k / 0.22u, a 20k pot between the inputs, 220 + 0.22u at its wiper, 1k feedback; and the level */
    const float CT = 0.22e-6f, k = 2.0f * (float)GP5_SAMPLE_RATE;
    float x = fx.tone * 0.01f, a = CT * (220.0f + 20000.0f * x * (1.0f - x));
    float n1 = a + 1000.0f * CT * x, d1 = 1000.0f * CT + a + 1000.0f * CT * (1.0f - x), d2 = 1000.0f * CT * a;
    float q = 1.0f / (1.0f + d1 * k + d2 * k * k), w = fx.level * (0.01f / FX_VOLTS) * q;
    fx.b0 = (1.0f + n1 * k) * w; fx.b1 = 2.0f * w; fx.b2 = (1.0f - n1 * k) * w;
    fx.a1 = (2.0f - 2.0f * d2 * k * k) * q; fx.a2 = (1.0f - d1 * k + d2 * k * k) * q;
}
GP5_COLD static void fx_init(void)           /* once, before the audio runs */
{
    const float IS2 = 2.0f * 2.52e-9f, VT = 0.0453f;
    float w = tanf(GP5_PI * 720.5f / (float)GP5_SAMPLE_RATE);
    fx.ha = w / (1.0f + w);
    for (int r = 0; r < FX_ROWS; r++) {      /* i = V / R + 2 Is sinh(V / nVt), by Newton */
        float R = 51000.0f + 500000.0f * (float)r / (float)(FX_ROWS - 1);
        float fc = 1.0f / (6.2831853f * R * 51e-12f);                    /* the 51 pF across it */
        if (fc > 0.45f * (float)GP5_SAMPLE_RATE) fc = 0.45f * (float)GP5_SAMPLE_RATE;
        w = tanf(GP5_PI * fc / (float)GP5_SAMPLE_RATE); fx_las[r] = w / (1.0f + w);
        fx_rows[r][0] = R / 4700.0f;
        for (int k = 1; k <= FX_TAB + 1; k++) {
            float u = (float)k / (float)FX_TAB, i = FX_IMAX * u * u, q = i / IS2, v = VT * logf(q + sqrtf(q * q + 1.0f));
            if (i * R < v) v = i * R;
            for (int n = 0; n < 8; n++) {
                float e = expf(v / VT), ie = 1.0f / e;
                v -= (v / R + IS2 * 0.5f * (e - ie) - i) / (1.0f / R + IS2 / VT * 0.5f * (e + ie));
            }
            fx_rows[r][k] = v / (i * 4700.0f);
        }
    }
    fx.comp_on = fx.ts_on = fx.over = 0; fx.slope = 0.67f;               /* params.h's defaults */
    fx.thr = fx.thr_to = -25.0f; fx.makeup = fx.makeup_1 = fx.makeup_to = 6.0f;
    fx.pos = fx.pos_to = 20.0f * FX_POS; fx.tone = fx.tone_to = 50.0f; fx.level = fx.level_to = 80.0f;
    fx.la = fx_las[(int)fx.pos]; fx.tab_next = 0;
    fx_reset(); fx_tone_coefs();
}

static inline __attribute__((always_inline)) void fx_comp(float *x)
{
    float want = fx.comp_on && !fx.over ? 1.0f : 0.0f;
    for (int b = 0; b < FX_N; b += FX_CTL, x += FX_CTL) {
        float pk = 1e-6f, o, t = 0, gr, g1, g = fx.g, dg;
        for (int i = 0; i < FX_CTL; i++) { float a = fabsf(x[i]); if (a > pk) pk = a; }
        fx.env *= 1.0f - FX_DT / 0.015f;
        fx.thr += (fx.thr_to - fx.thr) * (FX_DT / 0.013f);
        fx.makeup_1 += (fx.makeup_to - fx.makeup_1) * (FX_DT / 0.008f); fx.makeup += (fx.makeup_1 - fx.makeup) * (FX_DT / 0.008f);
        if (pk > fx.env) fx.env = pk;
        o = 6.0206f * fx_log2(fx.env) - fx.thr + 5.0f;
        if (o > 10.0f) t = (o - 5.0f) * fx.slope; else if (o > 0) t = o * o * 0.05f * fx.slope;
        fx.fast += (t - fx.fast) * (t > fx.fast ? FX_DT / 0.010f : FX_DT / 0.022f);
        if (t > fx.slow) fx.slow += (t - fx.slow) * (FX_DT / 0.010f);
        else { float h = fx.mem * 0.1f; fx.slow += (t - fx.slow) * (FX_DT / (0.17f + 1.5f * (h > 1.0f ? 1.0f : h))); }
        gr = 0.5f * (fx.fast + fx.slow);
        fx.mem += (gr - fx.mem) * (FX_DT / 2.0f);
        if (fx.cmix < want) { fx.cmix += 0.0625f; if (fx.cmix > 1.0f) fx.cmix = 1.0f; }      /* on / off: 5 ms */
        else if (fx.cmix > want) { fx.cmix -= 0.0625f; if (fx.cmix < 0) fx.cmix = 0; }
        g1 = fx.cmix > 0 ? fx_exp2(fx.cmix * (fx.makeup - gr) * 0.1660964f) : 1.0f;
        dg = (g1 - g) * (1.0f / FX_CTL);
        for (int i = 0; i < FX_CTL; i++) { g += dg; x[i] *= g; }
        fx.g = g1;
    }
}
/* one step of a setting's glide, a block */
static inline float fx_glide(float v, float to)
{
    float d = to - v;
    return fabsf(d) < 0.02f ? to : v + d * 0.1f;
}
/* glide: a setting is on its way. Every coefficient then moves in a line across the block, and the diodes' curve is read
 * between two rows; still, from fx_tab, which is the same curve worked out (cheaper) */
static inline __attribute__((always_inline)) void fx_ts_block(float *x, const int glide)
{
    const float idx = (float)FX_TAB / __builtin_sqrtf(FX_IMAX * 4700.0f), ha = fx.ha, st = 1.0f / FX_N;
    float la = fx.la, b0 = fx.b0, b1 = fx.b1, b2 = fx.b2, a1 = fx.a1, a2 = fx.a2, p = 0;
    float dla = 0, db0 = 0, db1 = 0, db2 = 0, da1 = 0, da2 = 0, dp = 0;
    float hz = fx.hz, lz = fx.lz, s1 = fx.s1, s2 = fx.s2, m = fx.tmix, dm = 0;
    float want = fx.ts_on && !fx.over ? 1.0f : 0.0f;
    const float *t0 = fx_tab, *t1 = fx_tab;
    if (m < want) dm = 0.25f / FX_N; else if (m > want) dm = -0.25f / FX_N;                  /* on / off: 5 ms */
    if (glide) {
        float p0 = fx.pos, p1 = fx_glide(p0, fx.pos_to);
        int row = (int)p0;
        if (p1 < p0 && (float)row == p0) row--;              /* (from a row down: the pair below it) */
        if (row > FX_ROWS - 2) row = FX_ROWS - 2;
        if (row < 0) row = 0;
        if (p1 > (float)(row + 1)) p1 = (float)(row + 1);    /* one pair of rows a block */
        if (p1 < (float)row) p1 = (float)row;
        if (p1 != p0) fx.tab_next = 0;
        fx.pos = p1; p = p0 - (float)row; dp = (p1 - p0) * st;
        t0 = fx_rows[row]; t1 = fx_rows[row + 1];
        fx.la = fx_las[row] + (p1 - (float)row) * (fx_las[row + 1] - fx_las[row]);
        fx.tone = fx_glide(fx.tone, fx.tone_to); fx.level = fx_glide(fx.level, fx.level_to);
        fx_tone_coefs();
        dla = (fx.la - la) * st; db0 = (fx.b0 - b0) * st; db1 = (fx.b1 - b1) * st; db2 = (fx.b2 - b2) * st;
        da1 = (fx.a1 - a1) * st; da2 = (fx.a2 - a2) * st;
    }
    for (int j = 0; j < FX_N; j++) {
        float in = x[j], v = in * FX_VOLTS, d = (v - hz) * ha, h, a, f, y, g;
        int i;
        if (glide) { la += dla; b0 += db0; b1 += db1; b2 += db2; a1 += da1; a2 += da2; p += dp; }
        hz += d; h = v - hz; hz += d;
        d = (h - lz) * la; h = lz + d; lz = h + d;
        a = __builtin_sqrtf(fabsf(h)) * idx;
        if (a > (float)FX_TAB) a = (float)FX_TAB;
        i = (int)a; f = a - (float)i;
        g = t0[i] + f * (t0[i + 1] - t0[i]);
        if (glide) g += p * (t1[i] + f * (t1[i + 1] - t1[i]) - g);
        v += h * g;
        y = b0 * v + s1; s1 = b1 * v - a1 * y + s2; s2 = b2 * v - a2 * y;
        m += dm;
        x[j] = in + m * (y - in);
    }
    fx.hz = hz; fx.lz = lz; fx.s1 = s1; fx.s2 = s2;
    fx.tmix = m < 0.001f ? 0 : m > 0.999f ? 1.0f : m;
}
/* the table for the drive in use, once it is still: an eighth a block */
static inline __attribute__((always_inline)) void fx_table(void)
{
    int r = (int)fx.pos, n = fx.tab_next + 33;
    float f;
    if (r > FX_ROWS - 2) r = FX_ROWS - 2;
    f = fx.pos - (float)r;
    if (n > FX_TAB + 2) n = FX_TAB + 2;
    for (int k = fx.tab_next; k < n; k++) fx_tab[k] = fx_rows[r][k] + f * (fx_rows[r + 1][k] - fx_rows[r][k]);
    fx.tab_next = n;
}
static inline __attribute__((always_inline)) void fx_ts(float *x)
{
    if (fx.pos != fx.pos_to || fx.tone != fx.tone_to || fx.level != fx.level_to || fx.tab_next < FX_TAB + 2) {
        fx_ts_block(x, 1);
        if (fx.pos == fx.pos_to && fx.tab_next < FX_TAB + 2) fx_table();
    } else fx_ts_block(x, 0);
}
/* anything to do on this block? */
static inline int fx_active(void) { return ((fx.comp_on || fx.ts_on) && !fx.over) || fx.cmix > 0 || fx.tmix > 0 || fx.g != 1.0f; }
/* one block, Q31, in to out (may be the same) */
GP5_CODE_RAM static void fx_run(const int32_t *in, int32_t *out)
{
    for (int i = 0; i < FX_N; i++) fx_x[i] = (float)in[i] * (1.0f / 2147483648.0f);
    if ((fx.comp_on && !fx.over) || fx.cmix > 0 || fx.g != 1.0f) fx_comp(fx_x);
    if ((fx.ts_on && !fx.over) || fx.tmix > 0) fx_ts(fx_x);
    for (int i = 0; i < FX_N; i++) {
        float v = fx_x[i] * 2147483648.0f;
        out[i] = v >= 2147483520.0f ? 0x7FFFFFFF : v <= -2147483520.0f ? -0x7FFFFFFF : (int32_t)v;
    }
}
static inline __attribute__((always_inline)) void fx_param(uint32_t id, int32_t value)
{
    float v = (float)value;
    fx.over = 0;                             /* (another try after running out of time) */
    if (id == GP5_P_COMP) fx.comp_on = value != 0;
    else if (id == GP5_P_CREDUCT) fx.thr_to = -0.5f * v;
    else if (id == GP5_P_CGAIN) fx.makeup_to = v;
    else if (id == GP5_P_CMODE) fx.slope = value ? 0.9f : 0.67f;
    else if (id == GP5_P_TS) fx.ts_on = value != 0;
    else if (id == GP5_P_TDRIVE) fx.pos_to = v * FX_POS;
    else if (id == GP5_P_TTONE) fx.tone_to = v;
    else if (id == GP5_P_TLEVEL) fx.level_to = v;
}
#endif
