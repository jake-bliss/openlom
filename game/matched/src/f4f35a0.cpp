#include "../../include/lom/unit.h"
struct H { unsigned short a; unsigned short n; };
struct S { char p0[0x34]; char lom_gap_0[8]; unsigned flags; char p1[0x44 - 0x38]; char lom_gap_1[12]; H *h; float t; int g() __asm__("__ZN5G10Ob23imp_sprite_tick_by_timeEv"); int f() __asm__("__ZN1S1fEv$0d180843"); };
int S::f()
{
    int ok = 0;
    unsigned short n = h->n;
    if (((unsigned short)(int)t) == n - 1) {
        flags |= 0x100;
        return 1;
    }
    if (g()) {
        ok = 1;
        t = (float)(unsigned short)(h->n - 1);
    }
    return ok;
}
