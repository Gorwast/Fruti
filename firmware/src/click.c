/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */
/* The metronome's click (1.1, Ideas Discussion #131): MENU > AUDIO CLICK (OFF / REC / ON), CLICK LEVEL (LOW / MID / HIGH)
 * and COUNT-IN (OFF / 1 BAR / 2 BARS). seq.c decides when a beat clicks (click_beat: the song tempo's quarter notes, 4/4,
 * the bar's first beat accented; the count-in's beats whatever CLICK is); this file makes the sound. A short sine blip
 * that decays away (no sample): 1760 Hz on the bar's first beat, 1320 Hz on the others, 6 dB quieter; ~6 ms
 * decay constant, silent after ~35 ms. It is added after the master (audio.c audio_block, after uac_tap and USB LEVEL):
 * never through the FX, the reverb or the limiter, never into a recording (the sequence or USB audio), only into the
 * DAC (headphones / line out, the speaker), scaled by MASTER as the rest of what the DAC gets.
 * The MENU's three settings are bits of a byte no engine uses (ui.c ui_rec_prefs), copied here every UI frame
 * (ui_input.c); 0 in every older setting = OFF / MID / OFF, today's behaviour. */
enum { CLICK_OFF, CLICK_REC, CLICK_ON };
static volatile uint8_t click_mode;         /* CLICK_*: when the beats click while the transport runs */
static volatile uint8_t click_lvl = 1;      /* 0 LOW 1 MID 2 HIGH */
static volatile uint8_t cin_bars;           /* COUNT-IN: 0 off, 1 or 2 bars */
static volatile uint8_t click_req;          /* seq.c: 1 a beat, 2 the bar's first; the next block starts it */
/* the magic circle (s, c: a sine and its quadrature) at k = 2 sin(pi f / FS), Q15; env Q15, decaying 1/256 a sample */
#define CLICK_K_DOWN 8195                    /* 1760 Hz */
#define CLICK_K_BEAT 6154                    /* 1320 Hz */
#define CLICK_AMP 16384                      /* the circle's amplitude */
static const uint16_t CLICK_GAIN[3] = {1024, 2048, 4096};   /* LOW MID HIGH, Q12: the downbeat's peak -18 / -12 / -6 dB
                                                             * of a full-scale mix (Q15) at MASTER's top */
static struct { int32_t s, c, k, env, g; } clk;

/* add the click to one block of DAC samples (stereo Q15, after the master): out of line, a loop only while it sounds */
static __attribute__((noinline)) void click_render(int32_t *out, uint32_t n)
{
    uint32_t i;
    int32_t s, c, k, env, g;
    if (click_req) {
        uint32_t down = click_req == 2u;
        clk.s = 0;                                  /* (from 0: no step at the start) */
        clk.c = CLICK_AMP;
        clk.k = down ? CLICK_K_DOWN : CLICK_K_BEAT;
        clk.env = 32767;
        clk.g = CLICK_GAIN[click_lvl % 3u] >> (down ? 0 : 1);   /* Q12: the downbeat x1, a beat x0.5 (-6 dB) */
        click_req = 0;
    }
    if (clk.env <= 0)
        return;
    s = clk.s; c = clk.c; k = clk.k; env = clk.env;
    g = (int32_t)(((uint32_t)clk.g * song.master_q12) >> 12);   /* (MASTER, as the rest of the DAC's signal) */
    for (i = 0; i < n; i++) {
        int32_t v, l, r;
        s += (k * c) >> 15;
        c -= (k * s) >> 15;
        v = (((s * env) >> 15) * g) >> 12;
        env -= (env >> 8) + 1;
        if (env < 0)
            env = 0;
        l = out[2u * i] + v;
        r = out[2u * i + 1u] + v;
        out[2u * i] = l > 32767 ? 32767 : l < -32767 ? -32767 : l;
        out[2u * i + 1u] = r > 32767 ? 32767 : r < -32767 ? -32767 : r;
    }
    clk.s = s; clk.c = c; clk.env = env;
}

/* FRUTI power-on chime: a lush, glassy Frutiger Aero Cmaj9 crystalline droplet arpeggio (6 magic-circle sine/bell
 * partials with soft 3 ms attack, smooth exponential Q20 decay, and subtle stereo spread). Triggered once at boot when
 * MENU > AUDIO > BOOT CHIME is ON (ui.c PREF_CHIME_OFF clear), or previewed when enabled in MENU. Zero CPU once idle. */
#define CHIME_N 6u
static volatile uint8_t chime_req;
static uint8_t chime_on;
static struct {
    int32_t s, c, k, env;
    uint32_t delay, atk;
    uint16_t gain;
    uint8_t sh, pl, pr;
} chm[CHIME_N] __attribute__((section(".pool")));

static void chime_start(void) { chime_req = 1; }

static __attribute__((noinline)) void chime_render(int32_t *out, uint32_t n)
{
    static const struct { int16_t k; uint16_t delay, gain; uint8_t sh, pl, pr; } PART[CHIME_N] = {
        {2442,     0u, 1900u, 13u, 168u,  88u},   /* C5  (523.3 Hz) warm crystal root */
        {3658,  2205u, 1700u, 13u,  92u, 164u},   /* G5  (784.0 Hz) glassy fifth */
        {4608,  4410u, 1550u, 13u, 180u,  76u},   /* B5  (987.8 Hz) Frutiger maj7 shimmer */
        {5478,  6615u, 1450u, 13u,  76u, 180u},   /* D6 (1174.7 Hz) bright aqua 9th */
        {6144,  9261u, 1600u, 13u, 148u, 108u},   /* E6 (1318.5 Hz) airy bell crown */
        {7307,  9261u,  820u, 12u, 108u, 148u},   /* G6 (1568.0 Hz) crystalline sparkle overtone */
    };
    uint32_t i, p, any = 0;
    int32_t mg;
    if (chime_req) {
        chime_req = 0;
        for (p = 0; p < CHIME_N; p++) {
            chm[p].s = 0;
            chm[p].c = 16384;
            chm[p].k = PART[p].k;
            chm[p].env = 1 << 20;
            chm[p].delay = PART[p].delay;
            chm[p].atk = 0;
            chm[p].gain = PART[p].gain;
            chm[p].sh = PART[p].sh;
            chm[p].pl = PART[p].pl;
            chm[p].pr = PART[p].pr;
        }
        chime_on = 1;
    }
    if (!chime_on)
        return;
    mg = (int32_t)song.master_q12;
    for (i = 0; i < n; i++) {
        int32_t l = 0, r = 0;
        for (p = 0; p < CHIME_N; p++) {
            int32_t s, c, k, env, a, v;
            if (chm[p].env < 4096)
                continue;
            if (chm[p].delay) {
                chm[p].delay--;
                continue;
            }
            s = chm[p].s; c = chm[p].c; k = chm[p].k; env = chm[p].env;
            s += (k * c) >> 15;
            c -= (k * s) >> 15;
            chm[p].s = s; chm[p].c = c;
            a = (int32_t)(chm[p].atk < 128u ? ++chm[p].atk * 2u : 256u);
            v = (((((s * (env >> 5)) >> 15) * a) >> 8) * (int32_t)chm[p].gain) >> 12;
            env -= (env >> chm[p].sh) + 1;
            chm[p].env = env < 4096 ? 0 : env;
            l += (v * (int32_t)chm[p].pl) >> 8;
            r += (v * (int32_t)chm[p].pr) >> 8;
        }
        l = out[2u * i] + ((l * mg) >> 12);
        r = out[2u * i + 1u] + ((r * mg) >> 12);
        out[2u * i] = l > 32767 ? 32767 : l < -32767 ? -32767 : l;
        out[2u * i + 1u] = r > 32767 ? 32767 : r < -32767 ? -32767 : r;
    }
    for (p = 0; p < CHIME_N; p++)
        if (chm[p].env >= 4096)
            any = 1;
    if (!any)
        chime_on = 0;
}
