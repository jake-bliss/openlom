#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct G3KSub {
    LOM_VPI f529180() __asm__("__ZN5G12Sl7f529180Ev");
    LOM_VPI f5291c0() __asm__("__ZN5G12Sl7f5291c0Ev");
    int f521e30() __asm__("__ZN5G11Id16unit_type_is_airEv");
    int f521eb0() __asm__("__ZN5G11Id10bit_521eb0Ev");
    LOM_VPI f5291a0() __asm__("__ZN5G12Sl7f5291a0Ev");
    int *f521e00() __asm__("__ZN5G11Id20unit_type_get_recordEv");
};
struct __attribute__((aligned(8))) G3KUnit {
    char p[0xc4];
    char lom_gap_0[188]; G3KSub s;
    int unit_class_468df0();
};
int G3KUnit::unit_class_468df0()
{
    if (s.f529180()) return 0;
    if (s.f5291c0()) return 1;
    if (s.f521e30()) return 3;
    if (s.f521eb0()) return 3;
    if (s.f5291a0()) return 0xe;
    int *q = s.f521e00();
    if (!q) return -1;
    switch (q[(114)]) {
    case 0x23: return 4;
    case 0x18: case 0x19: case 0x1a: return 5;
    case 0x22: return 6;
    case 0x21: return 7;
    case 0x16: return 8;
    case 8: return 9;
    case 0x1c: case 0x1d: return 10;
    case 7: return 0xb;
    case 2: return 0xc;
    case 0x1e: return 0xd;
    case 0x1f: return 0xf;
    case 0: return 0x10;
    case 0x20: return 0x11;
    case 6: return 0x12;
    case 9: return 0x13;
    case 0x1b: return 0x14;
    case 0x17: return 0x15;
    default: return 99;
    }
}
