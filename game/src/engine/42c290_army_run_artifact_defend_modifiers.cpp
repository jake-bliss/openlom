#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
struct __attribute__((aligned(8))) G1DT42c290 {
    char p0[0x28];
    char lom_gap_0[40]; int id;
    char lom_gap_1[4]; char p1[0x20];
    char lom_gap_2[32]; int cnt;
    char lom_gap_3[4]; char q[0x74];
    void f42c210(int a, int b) __asm__("__ZN10G1DS42c21029art_list_run_defend_modifiersEii");
};
void __fastcall army_run_artifact_defend_modifiers(G1DT42c290 *a)
{
    int i = 0;
    if (a->cnt > 0) {
        G1DT42c290 *t = (G1DT42c290 *)((char *)a + (384));
        do {
            t->f42c210(a->id, i);
            i++;
#ifdef __LP64__
            t = (G1DT42c290 *)lom_slot4c_nextp((char *)t);
#else
            t = (G1DT42c290 *)((char *)t + 0x4c);
#endif
        } while (i < a->cnt);
    }
}
