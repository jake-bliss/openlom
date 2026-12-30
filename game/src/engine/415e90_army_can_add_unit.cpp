#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int g_5cd2f0;
extern char *g_5cd2f4;
struct Qp {
    Map *map_get() __asm__("__ZN4G9Ct7map_getEv");
};
struct ArmyH : ArmyA {
    int army_can_add_unit(int idx);
    int f415430() __asm__("__ZN5ArmyH20army_count_championsEv");
    int f4154a0() __asm__("__ZN5ArmyH16army_count_boatsEv");
};
int ArmyH::army_can_add_unit(int idx)
{
    int isf = 0;
    char *u;
    if (idx >= 0 && idx < g_5cd2f0 && g_5cd2f4 != 0)
        u = g_5cd2f4 + ((lom_ix(idx * 1000) - 0) / 1000 * 1104 + 0);
    else
        u = 0;
    if (u != 0) {
        int b;
        switch (PF(u, int, 456)) {
        case 0: case 1: case 2: case 6: case 7: case 8: case 9: case 0xe: case 0xf: case 0x10:
        case 0x11: case 0x12: case 0x13: case 0x16: case 0x17: case 0x1b: case 0x1c: case 0x1d:
        case 0x1e: case 0x20: case 0x21:
            b = 0;
            break;
        case 3: case 4: case 5: case 10: case 0xb: case 0xc: case 0xd: case 0x14: case 0x15:
        case 0x18: case 0x19: case 0x1a: case 0x1f: case 0x22: case 0x23: case 0x24:
            b = 1;
            break;
        default:
            return 0;
        }
        if (PF(u, int, 456) == 0xf)
            isf = 1;
        if (b) {
            if (f415430() >= 3)
                return 0;
        } else {
            if (isf) {
                int c = this->location;
                ((Qp *)this)->map_get();
                Map *q = ((Qp *)this)->map_get();
                if ((q->loc_flags(c) & 0x80000) == 0)
                    return 0;
                if (f4154a0() >= 3)
                    return 0;
            }
            int n = this->unit_count - f415430();
            n -= f4154a0();
            if (n >= 9)
                return 0;
        }
        return 1;
    }
    return 0;
}
