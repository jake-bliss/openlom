#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int G9Jo::f4e91a0()
{
    G9Jc *s = &c;
    if (s->unit_is_leader()) return 0;
    if (s->f529180()) return 1;
    if (s->f5291c0()) return 2;
    if (s->f521e30()) return 3;
    if (s->f521eb0()) return 4;
    if (s->f5291a0()) return 0xd;
    G9Jt *t = s->f521e00();
    if (t == 0) return -1;
    switch (t->f164) {
    case 0x18: case 0x19: case 0x1a: return 5;
    case 0x23: case 0x24: return 6;
    case 0x15: case 0x22: return 7;
    case 0x21: return 8;
    case 0x16: return 9;
    case 8: return 10;
    case 7: return 0xb;
    case 0x1c: case 0x1d: return 0xc;
    case 0x14: return 0xe;
    case 0x1f: return 0xf;
    case 2: return 0x10;
    case 0x1e: return 0x11;
    case 0: return 0x12;
    case 0x20: return 0x13;
    case 6: return 0x14;
    case 0x1b: return 0x15;
    case 9: return 0x16;
    }
    return 99;
}
