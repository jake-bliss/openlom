#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/uslot.h"
extern char spell_table[];
struct Tt {
    int *f4efe80(int) __asm__("__ZN1T12cls4_get_recEi");
};
struct Slot {
    int *f529180() __asm__("__ZN5G12Sl7f529180Ev");
    int *f521e00() __asm__("__ZN5G11Id20unit_type_get_recordEv");
    int f4287c0(int) __asm__("__ZN5G1DS419art_has_type_4287c0Ei");
};
struct __attribute__((aligned(8))) Pr {
    int *f4f1df0() __asm__("__ZN4G10Q20combat_lookup_4f1df0Ev");
    int d[3];
char lom_gap_0[12]; };
struct ArmyH : ArmyA {
    int army_can_cast_spell(int *p);
};
int *f427b80(int) __asm__("__Z12art_type_defi");
int ArmyH::army_can_cast_spell(int *p)
{LOM_UNSHIFTED("src/eng/41cdf0_army_can_cast_spell.cpp: view unknown step: A:__ZN5ArmyH19army_can_cast_spellEPi:t + 0x0 as T:G1DS4@src/eng/4287c0_art_has_type_4287c0.cpp");
    int *a = ((Tt *)&spell_table)->f4efe80(p[0]);
    if (a == 0)
        return 0;
    int idx = p[(20)];
    if (idx < 0)
        idx = 0;
    int *q = ((Pr *)p)->f4f1df0();
    Slot *s = (Slot *)(USLOT(this, idx));
    int *u = s->f529180();
    int *w = s->f521e00();
    int lim = a[(12)];
    int cap = 0;
    if (q != 0) {
        if ((f427b80(q[0])[(8)] & 0x60000) == 0) {
            lim = 0;
        } else {
            if ((f427b80(q[0])[(8)] & 0x20000) != 0 && u != 0)
                cap = lom_cld(8, &(u[(10)]));
            if ((f427b80(q[0])[(8)] & 0x40000) != 0)
                cap += q[2];
        }
    } else {
        if (u == 0)
            return 0;
        cap = lom_cld(8, &(u[(10)]));
    }
    if (cap < lim)
        return 0;
    if (q == 0) {
        if (u[(6)] < a[(25)])
            return 0;
        if (w[(14)] != a[(4)]) {
            if (s->f4287c0(p[0]) == 0)
                return 0;
        }
    }
    return 1;
}
