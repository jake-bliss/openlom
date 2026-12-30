#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
extern char g_5ae958[];
struct Ty {
    int pad[6];
    char lom_gap_0[8]; int *tbl;
};
struct Qm {
    void f4a9a60(unsigned *, int) __asm__("__ZN3Map12get_flagwordEPji");
};
struct ArmyH : ArmyUnit {
    int army_tu_414d00(char *o);
    Ty *map_get() __asm__("__ZN4G9Ct7map_getEv");
    int f4e72b0(int) __asm__("__lom_abi_2c87786065");
};
int ArmyH::army_tu_414d00(char *o)
{
    unsigned fl;
    if (((ArmyUnit *)this)->army_count_boats() <= 0)
        return 1;
    unsigned b = (unsigned char)o[0x24];
    if ((b & 8) != 0)
        return 1;
    int cls = location;
    Ty *ty = map_get();
    Qm *qm = (Qm *)&g_5ae958;
    qm->f4a9a60(&fl, ty->tbl[(b & 7) + cls * 8]);
    ((ArmyUnit *)this)->army_layout_unit_groups();
    if ((fl & 0x80000) != 0) {
        if ((fl & 0x40000) != 0)
            goto L19;
        if (((ArmyUnit *)this)->army_any_boat_in_mask(PF(o, unsigned, 8)) == 0) {
            if (((ArmyUnit *)this)->army_tu_414c40(PF(o, unsigned, 8)) != 0)
                return 1;
            if (((ArmyUnit *)this)->army_tu_414be0(PF(o, unsigned, 8)) != 0)
                return 1;
            if (((ArmyUnit *)this)->army_tu_414ca0(PF(o, unsigned, 8)) != 0)
                return 1;
        }
        unsigned m = PF(o, unsigned, 8);
        int i = 0;
        if (unit_count > 0) {
            char *p = (char *)this + (384);
            do {
                if ((m & (1 << i)) != 0 && ((ArmySlots *)p)->f415470() == 0) {
                    int r = f4e72b0(i);
                    if (r == -1)
                        return 0;
                    if ((m & (1 << r)) == 0)
                        return 0;
                }
                i++;
                p += (120);
            } while (i < unit_count);
        }
    }
    if ((fl & 0x40000) == 0)
        return 1;
L19:
    if ((fl & 0x80000) == 0 && ((ArmyUnit *)this)->army_any_boat_in_mask(PF(o, unsigned, 8)) != 0)
        return 0;
    return 1;
}
