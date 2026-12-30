#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
extern char g_5aa12c[];
struct Sl {
    unsigned f521e30() __asm__("__ZN5G11Id16unit_type_is_airEv");
    int f521e90() __asm__("__ZN7T521e9027unit_type_carrying_capacityEv");
    unsigned f521e70() __asm__("__ZN5G11Id10bit_521e70Ev");
    unsigned f521e50() __asm__("__ZN5G11Id10bit_521e50Ev");
};
struct Ab {
    int army_has_prisoners() __asm__("__ZN5G8Ent18army_has_prisonersEv");
};
struct Cb {
    int *f482ac0(int, int) __asm__("__ZN9GameState4findEii");
};
struct ArmyH : ArmyA {
    void army_eval_strength();
};
void ArmyH::army_eval_strength()
{
    int a = 0, sum = 0, tot = 0, d = 0, c = 0, e = 0;
    int i = 0;
    int *me = (int *)this;
    if (0 < me[(38)]) {
        Sl *s = (Sl *)(me + (96));
        do {
            if (s->f521e30() != 0)
                sum += s->f521e90();
            else
                a++;
            if (s->f521e70() != 0) {
                d += s->f521e90();
                if (s->f521e50() == 0)
                    e++;
            } else {
                if (s->f521e30() == 0)
                    c++;
            }
            i++;
#ifdef __LP64__
            s = (Sl *)lom_slot4c_nextp((char *)s);
#else
            s = (Sl *)((char *)s + 0x4c);
#endif
            tot = sum;
        } while (i < me[(38)]);
    }
    if (((Ab *)this)->army_has_prisoners() != 0) {
        int *o = ((Cb *)&g_5aa12c)->f482ac0(me[(594)], 0);
        if (o != 0 && (i = 0, 0 < o[(38)])) {
            Sl *s = (Sl *)(o + (96));
            do {
                if (s->f521e30() != 0)
                    tot += s->f521e90();
                else
                    a++;
                if (s->f521e70() != 0) {
                    d += s->f521e90();
                    if (s->f521e50() == 0)
                        e++;
                } else {
                    if ((LOM_I2P(Sl *, (LOM_P2I(this) - ( 0 - lom_cm ( lom_offmap230_v , lom_offmap230_s , 230 , 0 - lom_ix ( LOM_P2I(o) ) ) )) + LOM_P2I(s)))->f521e30() == 0)
                        c++;
                }
                i++;
#ifdef __LP64__
                s = (Sl *)lom_slot4c_nextp((char *)s);
#else
                s = (Sl *)((char *)s + 0x4c);
#endif
            } while (i < o[(38)]);
        }
    }
    lom_cst(8, &(me[(42)]),  (0));
    if (a <= tot)
        lom_cst(8, &(me[(42)]),  (0x100000));
    if (c <= d)
        me[(42)] |= 0x80000;
    if (e == 0)
        me[(42)] |= 0x40000;
}
