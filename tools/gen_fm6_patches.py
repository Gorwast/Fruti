#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments
"""FM6 factory patches (src/eng_fm6.c) -> a C header of packed 128-byte voices.

  tools/gen_fm6_patches.py OUT.h

Felucca's own patches, made for it (no factory ROM data of any instrument): written here as readable
operator settings, packed in the generic 128-byte 6-operator voice layout (the 32-voice bank's record).
Operators are listed as OP1..OP6; the packed record starts with OP6, as the format does.
"""
import sys
from pathlib import Path


def op(r=(99, 99, 99, 99), l=(99, 99, 99, 0), ol=0, fc=1, ff=0, det=7, mode=0, kvs=0, ams=0, rs=0,
       bp=39, ld=0, rd=0, lc=0, rc=0):
    return dict(r=r, l=l, ol=ol, fc=fc, ff=ff, det=det, mode=mode, kvs=kvs, ams=ams, rs=rs, bp=bp, ld=ld, rd=rd,
                lc=lc, rc=rc)


def voice(name, alg, ops, fb=0, oks=1, pr=(99, 99, 99, 99), pl=(50, 50, 50, 50), lfs=35, lfd=0, lpmd=0, lamd=0,
          lks=1, lfw=0, lpms=3, trnsp=24):
    """the 155-byte single-voice layout (OP6 first); alg 1..32"""
    assert len(ops) == 6 and 1 <= alg <= 32 and len(name) <= 10
    v = []
    for o in reversed(ops):                        # OP6 .. OP1
        v += list(o["r"]) + list(o["l"]) + [o["bp"], o["ld"], o["rd"], o["lc"], o["rc"], o["rs"], o["ams"],
                                            o["kvs"], o["ol"], o["mode"], o["fc"], o["ff"], o["det"]]
    v += list(pr) + list(pl) + [alg - 1, fb, oks, lfs, lfd, lpmd, lamd, lks, lfw, lpms, trnsp]
    v += [ord(c) for c in name.ljust(10)]
    assert len(v) == 155
    return v


def pack(v):
    """155 -> the 128-byte record (the C side: eng_fm6.c fm6_pack)"""
    b = []
    for k in range(6):
        o = v[k * 21:k * 21 + 21]
        b += o[0:11]
        b += [(o[11] & 3) | (o[12] & 3) << 2, (o[13] & 7) | (o[20] & 15) << 3, (o[14] & 3) | (o[15] & 7) << 2,
              o[16], (o[17] & 1) | (o[18] & 31) << 1, o[19]]
    b += v[126:135]
    b += [(v[135] & 7) | (v[136] & 1) << 3]
    b += v[137:141]
    b += [(v[141] & 1) | (v[142] & 7) << 1 | (v[143] & 7) << 4, v[144]]
    b += v[145:155]
    assert len(b) == 128 and all(0 <= x < 128 for x in b)
    return b


INIT = voice("INIT VOICE", 1, [op(ol=99)] + [op() for _ in range(5)], lpms=3)

# FRUTI Frutiger Aero 6-op FM6 factory patches (OP1..OP6).
# Algorithm 5 = three pairs (1<-2, 3<-4, 5<-6 with feedback), 32 = six carriers.
PATCHES = [
    # F1: Iconic glassy Wii/DX7 crystalline tine electric piano (power-on Track 1)
    ("AQUA TINE", voice("AQUA TINE", 5, [
        op(r=(96, 26, 24, 64), l=(99, 78, 0, 0), ol=98, kvs=2, rs=3),
        op(r=(96, 52, 36, 76), l=(99, 72, 0, 0), ol=56, kvs=6, rs=3),
        op(r=(96, 22, 20, 52), l=(99, 94, 0, 0), ol=91, kvs=2, det=9, rs=2),
        op(r=(98, 66, 44, 62), l=(99, 64, 0, 0), ol=74, fc=14, kvs=6, rs=3),
        op(r=(95, 28, 22, 58), l=(99, 92, 0, 0), ol=82, det=5, kvs=1),
        op(r=(95, 42, 32, 60), l=(99, 80, 0, 0), ol=54, fc=2, kvs=3)],
        fb=2, lfs=32, lfd=28, lfw=4, lpms=2)),
    # F2: Sparkling translucent glass droplet / chime bell
    ("GLASS BELL", voice("GLASS BELL", 5, [
        op(r=(99, 42, 26, 36), l=(99, 82, 0, 0), ol=96, kvs=1),
        op(r=(99, 38, 26, 36), l=(99, 72, 0, 0), ol=76, fc=3, ff=50, kvs=3),
        op(r=(99, 46, 30, 40), l=(99, 74, 0, 0), ol=86, fc=2, ff=25, det=9, kvs=1),
        op(r=(99, 54, 32, 42), l=(99, 62, 0, 0), ol=72, fc=5, kvs=3),
        op(r=(99, 62, 42, 46), l=(99, 55, 0, 0), ol=80, fc=4, ff=12, det=5),
        op(r=(99, 64, 42, 46), l=(99, 50, 0, 0), ol=62, fc=7)],
        fb=0, lpms=0)),
    # F3: Smooth punchy 2000s liquid DnB & lounge FM bass (power-on Track 3)
    ("LIQUID BS", voice("LIQUID BS", 5, [
        op(r=(99, 44, 32, 74), l=(99, 86, 74, 0), ol=99, kvs=2),
        op(r=(99, 64, 44, 76), l=(99, 70, 52, 0), ol=78, kvs=5),
        op(r=(99, 58, 42, 74), l=(99, 74, 56, 0), ol=82, det=8, kvs=1),
        op(r=(99, 76, 54, 76), l=(99, 62, 36, 0), ol=76, fc=2, kvs=6),
        op(r=(99, 52, 36, 72), l=(99, 80, 68, 0), ol=72, fc=0, det=6),
        op(ol=0)],
        fb=1, lpms=0)),
    # F4: Playful glossy Wii / Mii Channel marimba
    ("WII MARIMB", voice("WII MARIMB", 5, [
        op(r=(99, 50, 38, 56), l=(99, 0, 0, 0), ol=99, kvs=2, rs=2),
        op(r=(99, 78, 54, 62), l=(99, 0, 0, 0), ol=72, fc=4, kvs=5, rs=3),
        op(r=(99, 68, 48, 58), l=(99, 0, 0, 0), ol=76, fc=4, det=8, kvs=3, rs=3),
        op(r=(99, 82, 54, 62), l=(99, 0, 0, 0), ol=48, fc=1, kvs=3, rs=3),
        op(r=(99, 56, 40, 58), l=(99, 0, 0, 0), ol=68, fc=2, det=6, kvs=2),
        op(ol=0)],
        fb=0, lpms=0)),
    # F5: Shimmering Windows Vista daylight sky glass pad
    ("SKY PAD", voice("SKY PAD", 5, [
        op(r=(38, 28, 38, 38), l=(99, 96, 92, 0), ol=92, det=4),
        op(r=(34, 28, 38, 38), l=(86, 92, 82, 0), ol=58, kvs=1),
        op(r=(38, 28, 38, 38), l=(99, 96, 92, 0), ol=92, det=11),
        op(r=(30, 24, 38, 38), l=(82, 90, 86, 0), ol=56, fc=2, kvs=1),
        op(r=(36, 28, 38, 38), l=(99, 94, 90, 0), ol=82, fc=2, det=8),
        op(r=(34, 28, 38, 38), l=(86, 90, 84, 0), ol=54, fc=3)],
        fb=2, lfs=28, lfd=55, lpmd=5, lfw=4, lpms=2)),
    # F6: Bubbly aquatic water-drop pluck with subtle upward pitch blip
    ("DROPLET", voice("DROPLET", 5, [
        op(r=(99, 54, 36, 62), l=(99, 48, 0, 0), ol=98, kvs=2, rs=2),
        op(r=(99, 76, 46, 64), l=(99, 32, 0, 0), ol=74, fc=3, kvs=5, rs=3),
        op(r=(99, 64, 42, 62), l=(99, 34, 0, 0), ol=78, fc=2, det=9, kvs=2, rs=2),
        op(r=(99, 80, 48, 64), l=(99, 28, 0, 0), ol=64, fc=5, kvs=4, rs=3),
        op(r=(99, 58, 38, 60), l=(99, 40, 0, 0), ol=68, det=5),
        op(ol=0)],
        fb=0, pr=(99, 84, 99, 99), pl=(42, 50, 50, 50), lpms=0)),
    # F7: Crystalline Aero harp / celesta keys
    ("AERO HARP", voice("AERO HARP", 5, [
        op(r=(99, 42, 28, 52), l=(99, 64, 0, 0), ol=96, kvs=2, rs=2),
        op(r=(99, 68, 42, 56), l=(99, 44, 0, 0), ol=70, fc=2, kvs=4, rs=2),
        op(r=(99, 50, 34, 54), l=(99, 58, 0, 0), ol=86, fc=2, det=9, kvs=2, rs=2),
        op(r=(99, 72, 46, 58), l=(99, 38, 0, 0), ol=68, fc=7, kvs=5, rs=3),
        op(r=(99, 46, 30, 52), l=(99, 52, 0, 0), ol=74, det=5, kvs=1),
        op(r=(99, 70, 44, 58), l=(99, 36, 0, 0), ol=56, fc=3, kvs=3)],
        fb=1, lfs=36, lfd=25, lpmd=2, lfw=4, lpms=1)),
    # F8: Bright glossy console / gadget UI notification chime
    ("UI CHIME", voice("UI CHIME", 32, [
        op(r=(99, 48, 32, 44), l=(99, 70, 0, 0), ol=94, fc=1, kvs=2),
        op(r=(99, 52, 34, 46), l=(99, 65, 0, 0), ol=84, fc=2, det=8, kvs=2),
        op(r=(99, 58, 38, 48), l=(99, 58, 0, 0), ol=78, fc=3, det=6, kvs=2),
        op(r=(99, 62, 40, 50), l=(99, 50, 0, 0), ol=74, fc=4, det=9, kvs=3),
        op(r=(99, 66, 42, 52), l=(99, 42, 0, 0), ol=68, fc=6, det=5, kvs=3),
        op(r=(99, 72, 46, 54), l=(99, 35, 0, 0), ol=62, fc=8, kvs=4)],
        fb=2, lfs=42, lpmd=2, lfw=4, lpms=2)),
]


def c_rows(b):
    return ",\n".join("     " + ", ".join(f"{x:3d}" for x in b[i:i + 16]) for i in range(0, len(b), 16))


def main(path):
    L = ["/* generated by tools/gen_fm6_patches.py: FM6's own factory patches, packed (128 bytes) */",
         "#pragma once", "#include <stdint.h>", f"#define FM6_NFACTORY {len(PATCHES)}",
         "static const uint8_t FM6_INIT[128] = {", c_rows(pack(INIT)), "};",
         f"static const uint8_t FM6_FACTORY[{len(PATCHES)}][128] = {{"]
    for name, v in PATCHES:
        L += [f"    {{/* {name} */", c_rows(pack(v)) + "},"]
    L += ["};"]
    Path(path).write_text("\n".join(L) + "\n")
    print(f"fm6 patches: {len(PATCHES)} -> {path}")


def js():
    """the same patches as the web editor's mock device holds them (web/editor.html FM6 INIT_PK, FACTORY_PK)"""
    a = lambda b: "[" + ",".join(str(x) for x in b) + "]"
    print("  const INIT_PK = " + a(pack(INIT)) + ";")
    print("  const FACTORY_PK = [")
    for name, v in PATCHES:
        print("    " + a(pack(v)) + ",   /* " + name + " */")
    print("  ];")


if __name__ == "__main__":
    js() if sys.argv[1] == "--js" else main(sys.argv[1])
