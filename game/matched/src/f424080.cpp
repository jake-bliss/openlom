#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) S { char p0[0x4c]; char lom_gap_0[76]; int count; char lom_gap_1[4]; int cur; char lom_gap_2[4]; char p1[0xc8 - 0x54]; char lom_gap_3[108]; int items[1][0x13]; void h(int) __asm__("__ZN5Ent4114army_set_stateEi"); void f() __asm__("__ZN1S1fEv$f068ad9f"); char lom_gap_4[44]; };
void S::f()
{
    for (int i = 0; i < count; i++) {
        if (lom_row(items, (lom_ix(i) * 76 - 0) / 76 * 120 + 0)[0] <= 0 && i == cur) h(8);
    }
}
