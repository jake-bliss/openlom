#include "../../include/lom/unit.h"
struct Item { char d[0x4c]; };
struct G { void g(int) __asm__("__ZN8G1CListC26champion_brain_list_removeEi"); };
extern G gcs;
struct __attribute__((aligned(8))) S { char p0[0x4c]; char lom_gap_0[76]; int count; char lom_gap_1[4]; char p1[0xe4 - 0x50]; char lom_gap_2[132]; int items[1][0x13]; void f(unsigned mask) __asm__("__ZN1S1fEj$f0ece2e6"); char lom_gap_3[44]; };
void S::f(unsigned mask)
{
    for (int i = 0; i < count; i++) {
        if (mask & (1 << i)) gcs.g(lom_row(items, (lom_ix(i) * 76 - 0) / 76 * 120 + 0)[0]);
    }
}
