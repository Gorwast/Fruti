/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 FRUTI Contributors
 * Based on Felucca (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */
/* FRUTI Aero preset overrides for the 6 engines living in the unmodified Felucca-Engines submodule
 * (ANALOG, PHASE, LOFI, TRIO, WHEEL, NOISE). Each wrapper engine_t lives in Flash .rodata and
 * reuses the submodule's exact DSP functions, parameter tables and preset counts (zero RAM cost,
 * full Felucca project/preset compatibility, clean submodule git status). */

/* 0 ANALOG: "PPBLBKULBPPK" (12 presets)
 * {WAVE(0=SAW,1=SQR,2=TRI,3=SIN,4=PWM,5=SYNC,6=SUB), DTN, MIX, NOIS, CUT, RES, DRV, KTR}, {A D S R}, fenv, mono */
static const preset_t FRUTI_ANALOG_PRESETS[] = {
    {"AERO SILK",  {4, 16, 68,  0,  72, 14,  0, 48}, {68, 88, 112, 92}, 14, 0, FX(0, 64, 28, 72), PAT(5)},
    {"VISTA PAD",  {0, 22, 64,  2,  66, 12,  0, 40}, {84, 92, 116, 98}, 12, 0, FX(0, 70, 32, 78), PAT(5)},
    {"LIQUID SUB", {3,  0,  0,  0,  46,  8, 14, 16}, { 0, 64, 108, 24},  6, 1, FX(0,  0,  0, 12), PAT(8)},
    {"LOUNGE LD",  {2,  8, 56,  0,  86, 18,  6, 64}, { 6, 72, 104, 48}, 16, 1, FX(0, 28, 44, 42), PAT(4)},
    {"BOSSA BS",   {6,  4, 48,  0,  52, 22, 12, 48}, { 0, 58,  46, 26}, 26, 1, FX(0,  0,  8, 16), PAT(2)},
    {"DEW KEYS",   {3,  7, 56,  0, 120,  0,  0, 32}, { 2, 82,  34, 72},  0, 0, FX(0, 40, 32, 52), PAT(6)},
    {"AQUA PLUCK", {0, 10, 56,  0,  34, 42,  0, 64}, { 0, 86,   0, 62}, 56, 0, FX(0, 32, 52, 46), PAT(3)},
    {"Y2K LEAD",   {5, 24, 62,  0,  92, 24, 10, 64}, { 3, 70,  96, 44}, 22, 1, FX(0, 36, 48, 38), PAT(4)},
    {"REESE LT",   {0, 26, 64,  0,  54, 28, 18, 48}, { 4, 76,  98, 32}, 18, 1, FX(0, 42, 16, 24), PAT(1)},
    {"HORIZON",    {4, 14, 52,  0,  80, 16,  0, 52}, {74, 86, 114, 94}, 16, 0, FX(0, 66, 30, 76), PAT(5)},
    {"BREEZE",     {2, 12, 44, 68,  46, 72,  0, 32}, {72, 92,  82, 88}, 32, 0, FX(0, 48, 38, 82), PAT(5)},
    {"SOLAR BRAS", {0, 12, 64,  0,  52, 18,  8, 64}, {26, 74,  92, 48}, 42, 0, FX(0, 34, 26, 48), PAT(6)},
};

static const engine_t FRUTI_ANALOG = {
    .name = "ANALOG",
    .page_title = {"OSC", "FLT"},
    .edit = {
        {"WAVE", F_ENUM, 0, 6, 0, N_ANALOG_WAVE, 0},
        {"DTN", F_INT, 0, 127, 10, 0, "ct"},
        {"MIX", F_PCT, 0, 127, 64, 0, 0},
        {"NOIS", F_PCT, 0, 127, 0, 0, 0},
        {"CUT", F_CUTOFF, 0, 127, 90, 0, 0},
        {"RES", F_PCT, 0, 127, 30, 0, 0},
        {"DRV", F_PCT, 0, 127, 0, 0, 0},
        {"KTR", F_PCT, 0, 127, 64, 0, 0},
    },
    .presets = FRUTI_ANALOG_PRESETS,
    .npresets = NELEM(FRUTI_ANALOG_PRESETS),
    .note_on = analog_note_on,
    .render = analog_render,
    .desc = analog_desc,
    .knob = {P_E4, P_E5, P_ATK, P_REL},
    .keep = 0x03,
};

/* 2 PHASE: "KUPUKU" (6 presets)
 * {WAVE, WAVE2, DCW, ENV, DTN, LINE, SUB, FOLD}, {A D S R}, fenv, mono */
static const preset_t FRUTI_PHASE_PRESETS[] = {
    {"GLASS EP",   {3, 0, 48, 56,  8, 0, 18,  0}, { 0,  86,  28, 72}, 0, 0, FX(0, 44, 34, 56), PAT(6)},
    {"PRISM BELL", {6, 0, 84, 54,  6, 0,  0,  0}, { 0,  94,   0, 88}, 0, 0, FX(0, 30, 42, 72), PAT(7)},
    {"AURORA STR", {0, 5, 52, 38, 16, 0, 14,  0}, {52,  90, 108, 84}, 0, 0, FX(0, 62, 30, 74), PAT(5)},
    {"BUBBLE PLK", {5, 0, 54, 72,  4, 0, 16,  0}, { 0,  74,  16, 56}, 0, 0, FX(0, 26, 48, 48), PAT(3)},
    {"PEARL ORG",  {3, 4, 42, 12, 10, 0, 24,  0}, { 2, 127, 120, 38}, 0, 0, FX(0, 48, 22, 46), PAT(6)},
    {"CRYSTAL",    {4, 7, 74, 48, 12, 0,  0, 12}, { 0,  90,  10, 82}, 0, 0, FX(0, 36, 44, 68), PAT(7)},
};

static const engine_t FRUTI_PHASE = {
    .name = "PHASE",
    .page_title = {"PHS", "LINE"},
    .edit = {
        {"WAVE", F_ENUM, 0, 7, 0, N_PD_WAVE, 0},
        {"WAVE2", F_ENUM, 0, 8, 0, N_PD_WAVE2, 0},
        {"DCW", F_PCT, 0, 127, 60, 0, 0},
        {"ENV", F_PCT, 0, 127, 64, 0, 0},
        {"DTN", F_INT, 0, 127, 0, 0, "ct"},
        {"LINE", F_ENUM, 0, 1, 0, N_PD_LINE, 0},
        {"SUB", F_PCT, 0, 127, 0, 0, 0},
        {"FOLD", F_PCT, 0, 127, 0, 0, 0},
    },
    .presets = FRUTI_PHASE_PRESETS,
    .npresets = NELEM(FRUTI_PHASE_PRESETS),
    .note_on = phase_note_on,
    .render = phase_render,
    .keep = 0x30,
    .knob = {P_E2, P_E3, P_E4, P_REL},
};

/* 3 LOFI: "LULBK" (5 presets)
 * {CHIP, WAVE, DUTY/WAV#, CRSH/DCY, SWP, VIB, ARP, TONE}, {A D S R}, fenv, mono */
static const preset_t FRUTI_LOFI_PRESETS[] = {
    {"DS CHIME",   {2, 4, 80,  0, 0, 14, 0, 118}, {0, 80,  20, 62}, 0, 0, FX(0, 24, 44, 52), PAT(7)},
    {"GADGET ARP", {2, 0, 36,  0, 0,  0, 2, 112}, {0, 68,  72, 46}, 0, 0, FX(0, 22, 46, 40), PAT(13)},
    {"POCKET LD",  {2, 4, 88,  0, 0, 18, 0, 108}, {2, 74,  92, 38}, 0, 1, FX(0, 28, 42, 36), PAT(4)},
    {"TINY BASS",  {2, 1,  0,  0, 0,  0, 0,  92}, {0, 56,  76, 24}, 0, 1, FX(0,  0, 10, 12), PAT(2)},
    {"TOY KEYS",   {4, 4, 72, 38, 0, 10, 0, 116}, {0, 64, 127, 56}, 0, 0, FX(0, 30, 34, 42), PAT(6)},
};

static const engine_t FRUTI_LOFI = {
    .name = "LOFI",
    .page_title = {"CHIP", "MOTN"},
    .edit = {
        {"CHIP", F_ENUM, 0, 4, 0, N_CHIP, 0},
        {"WAVE", F_ENUM, 0, 4, 0, N_RWAVE, 0},
        {"DUTY", F_INT, 0, 127, 64, 0, 0},
        {"CRSH", F_PCT, 0, 127, 0, 0, 0},
        {"SWP", F_PCT, 0, 127, 0, 0, 0},
        {"VIB", F_PCT, 0, 127, 0, 0, 0},
        {"ARP", F_ENUM, 0, 3, 0, N_RARP, 0},
        {"TONE", F_PCT, 0, 127, 127, 0, 0},
    },
    .presets = FRUTI_LOFI_PRESETS,
    .npresets = NELEM(FRUTI_LOFI_PRESETS),
    .note_on = lofi_note_on,
    .render = lofi_render,
    .knob = {P_E1, P_E2, P_E3, P_REL},
    .keep = 0x11,
    .amp = lofi_amp,
    .desc = lofi_desc,
};

/* 6 TRIO: "BLUPP" (5 presets)
 * {WAVE, INT2, INT3, DTN, MODE, CUT, RES, PW}, {A D S R}, fenv, mono */
static const preset_t FRUTI_TRIO_PRESETS[] = {
    {"LIQUID BS",  { 3,  0, -12,  8, 0, 58, 34, 64}, { 0, 64,  68, 28}, 34, 1, FX(0, 16, 12, 16), PAT(1)},
    {"SKY ARP",    { 2, 12,   0,  6, 0, 92, 22, 36}, { 0, 66,  86, 40}, 12, 0, FX(0, 34, 46, 42), PAT(13)},
    {"WATER BELL", {13,  0,  19,  5, 0, 98, 24, 64}, { 0, 90,   0, 82},  0, 0, FX(0, 30, 44, 64), PAT(7)},
    {"GLASS STR",  { 4, 12,   0, 12, 0, 82, 26, 64}, {64, 90, 112, 88}, 14, 0, FX(0, 60, 32, 74), PAT(5)},
    {"SUNNY PAD",  { 2,  7,  12, 10, 0, 74, 24, 48}, {72, 92, 114, 92}, 18, 0, FX(0, 64, 34, 78), PAT(5)},
};

static const engine_t FRUTI_TRIO = {
    .name = "TRIO",
    .page_title = {"OSC", "TONE"},
    .edit = {
        {"WAVE", F_ENUM, 0, 15, 0, N_TRIO_WAVE, 0},
        {"INT2", F_SEMI, -24, 24, 0, 0, 0},
        {"INT3", F_SEMI, -24, 24, -12, 0, 0},
        {"DTN", F_INT, 0, 50, 6, 0, "ct"},
        {"MODE", F_ENUM, 0, 3, 0, N_TRIO_MODE, 0},
        {"CUT", F_CUTOFF, 0, 127, 80, 0, 0},
        {"RES", F_PCT, 0, 127, 40, 0, 0},
        {"PW", F_PCT, 0, 127, 64, 0, 0},
    },
    .presets = FRUTI_TRIO_PRESETS,
    .npresets = NELEM(FRUTI_TRIO_PRESETS),
    .keep = 0x03,
    .note_on = trio_note_on,
    .render = trio_render,
    .knob = {P_E5, P_E6, P_E7, P_E1},
};

/* 7 WHEEL: "KKKKK" (5 presets)
 * {REG, SUB, BODY, TOP, PERC, CLICK, DRV, ROTR}, {A D S R}, fenv, mono */
static const preset_t FRUTI_WHEEL_PRESETS[] = {
    {"WII ORGAN",  { 1,  0, 0, 2, 3, 24,  0, 1}, {0, 64, 127, 52}, 0, 0, FX(0, 28, 22, 56), PAT(6)},
    {"BREEZE ORG", { 3,  0, 0, 1, 0, 16,  0, 1}, {4, 64, 127, 58}, 0, 0, FX(0, 34, 24, 60), PAT(5)},
    {"CAFE JAZZ",  { 4, -2, 0, 1, 2, 42,  6, 1}, {0, 64, 127, 42}, 0, 0, FX(0, 16, 18, 42), PAT(6)},
    {"SOLAR DRAW", { 6, -2, 0, 2, 4, 32, 12, 1}, {0, 64, 127, 50}, 0, 0, FX(0, 24, 24, 54), PAT(5)},
    {"CLUB ROTOR", {13,  0, 0, 1, 1, 48, 22, 2}, {0, 64, 127, 44}, 0, 0, FX(0, 20, 28, 46), PAT(6)},
};

static const engine_t FRUTI_WHEEL = {
    .name = "WHEEL",
    .page_title = {"BARS", "TONE"},
    .edit = {
        {"REG", F_ENUM, 0, 15, 4, N_DRW_REG, 0},
        {"SUB", F_INT, -8, 8, 0, 0, 0},
        {"BODY", F_INT, -8, 8, 0, 0, 0},
        {"TOP", F_INT, -8, 8, 0, 0, 0},
        {"PERC", F_ENUM, 0, 6, 0, N_DRW_PERC, 0},
        {"CLICK", F_PCT, 0, 127, 40, 0, 0},
        {"DRV", F_PCT, 0, 127, 0, 0, 0},
        {"ROTR", F_ENUM, 0, 2, 1, N_DRW_ROTR, 0},
    },
    .presets = FRUTI_WHEEL_PRESETS,
    .npresets = NELEM(FRUTI_WHEEL_PRESETS),
    .note_on = wheel_note_on,
    .render = wheel_render,
    .knob = {P_E0, P_E4, P_E6, P_E7},
    .block = wheel_block,
};

/* 11 NOISE: "FFUF" (4 presets)
 * {MODE, COLR, FREQ, RES, TRK, DENS, DRFT, CRSH/CLK}, {A D S R}, fenv, mono */
static const preset_t FRUTI_NOISE_PRESETS[] = {
    {"OCEAN SURF", {NZ_ANLG, 72,  64, 88,  96,   0, 84,  0}, {94, 92, 114, 96},  0, 0, FX(0, 48, 32, 86), PAT(5)},
    {"RAIN DROPS", {NZ_DUST, 26,  94, 78,  64, 102, 48,  0}, {14, 90, 127, 78},  0, 0, FX(0, 24, 36, 80), PAT(5)},
    {"UI BLIP",    {NZ_LFSR,  0, 120, 16, 127, 112,  0, 84}, { 0, 62,   0, 38},  0, 0, FX(0, 16, 36, 34), PAT(7)},
    {"WATER SHIM", {NZ_META, 12, 108, 48, 112,  28, 36, 12}, {16, 84,  56, 78}, 12, 0, FX(0, 44, 44, 72), PAT(7)},
};

static const engine_t FRUTI_NOISE = {
    .name = "NOISE",
    .page_title = {"SRC", "MOVE"},
    .edit = {
        {"MODE", F_ENUM, 0, 3, 0, N_NOISE_MODE, 0},
        {"COLR", F_PCT, 0, 127, 64, 0, 0},
        {"FREQ", F_CUTOFF, 0, 127, 80, 0, 0},
        {"RES", F_PCT, 0, 127, 30, 0, 0},
        {"TRK", F_PCT, 0, 127, 64, 0, 0},
        {"DENS", F_PCT, 0, 127, 0, 0, 0},
        {"DRFT", F_PCT, 0, 127, 0, 0, 0},
        {"CRSH", F_PCT, 0, 127, 0, 0, 0},
    },
    .presets = FRUTI_NOISE_PRESETS,
    .npresets = NELEM(FRUTI_NOISE_PRESETS),
    .note_on = noise_note_on,
    .render = noise_render,
    .knob = {P_E2, P_E3, P_E1, P_REL},
    .keep = 0xF3,
    .desc = noise_desc,
};
