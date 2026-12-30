#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/game/core/engine.h"
struct Gt {
    char *map_get() __asm__("__ZN4G9Ct7map_getEv");
    int f4a4c30(int) __asm__("__ZN3Map10tile_flagsEi");
    unsigned f4a4c50(int) __asm__("__ZN3Map9loc_flagsEi");
};
struct Sl {
    unsigned f521e30() __asm__("__ZN5G11Id16unit_type_is_airEv");
    unsigned f521e50() __asm__("__ZN5G11Id10bit_521e50Ev");
    unsigned f521e70() __asm__("__ZN5G11Id10bit_521e70Ev");
    int f522840(char *, int) __asm__("__ZN7T52284010obj_522840EiPc");
};
struct ArmyH : ArmyA {
    int army_best_score(int a);
    unsigned f420580() __asm__("__ZN6ArmyQL18army_player_420580Ev");
};
int ArmyH::army_best_score(int a)
{
    if (!f420580())
        return 0;
    int t = a;
    int cap = ((Gt *)((Gt *)this)->map_get())->f4a4c30(t);
    int best = 0;
    if ((PF(this, unsigned, 168) & 0x100000) != 0) {
        a = 0;
        if (0 < this->unit_count) {
            Sl *s = (Sl *)((char *)this + (384));
            do {
                if (s->f521e30() != 0) {
                    if (best < s->f522840(((Gt *)this)->map_get() + (328), cap))
                        best = s->f522840(((Gt *)this)->map_get() + (328), cap);
                }
                a++;
#ifdef __LP64__
                s = (Sl *)lom_slot4c_nextp((char *)s);
#else
                s = (Sl *)((char *)s + 0x4c);
#endif
            } while (a < this->unit_count);
            return best;
        }
    } else {
        ((Gt *)this)->map_get();
        Gt *g2 = (Gt *)((Gt *)this)->map_get();
        unsigned fl = g2->f4a4c50(t);
        a = 0;
        if ((fl & 0x80000) != 0) {
            if (0 < this->unit_count) {
                Sl *s = (Sl *)((char *)this + (384));
                do {
                    if (s->f521e70() != 0) {
                        if (best < s->f522840(((Gt *)this)->map_get() + (328), cap))
                            best = s->f522840(((Gt *)this)->map_get() + (328), cap);
                    }
                    a++;
#ifdef __LP64__
                    s = (Sl *)lom_slot4c_nextp((char *)s);
#else
                    s = (Sl *)((char *)s + 0x4c);
#endif
                } while (a < this->unit_count);
                return best;
            }
        } else if (0 < this->unit_count) {
            Sl *s = (Sl *)((char *)this + (384));
            do {
                if (s->f521e50() != 0) {
                    if (best < s->f522840(((Gt *)this)->map_get() + (328), cap))
                        best = s->f522840(((Gt *)this)->map_get() + (328), cap);
                }
                a++;
#ifdef __LP64__
                s = (Sl *)lom_slot4c_nextp((char *)s);
#else
                s = (Sl *)((char *)s + 0x4c);
#endif
            } while (a < this->unit_count);
        }
    }
    return best;
}
