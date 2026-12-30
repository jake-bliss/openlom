#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/eng_unit.h"
struct ArmyH : ArmyUnit {
    int army_merge_refusal_reason(ArmyH *o);
};
int ArmyH::army_merge_refusal_reason(ArmyH *o)
{LOM_UNSHIFTED("src/eng/415940_army_merge_into.cpp: view parted flow: A:__ZN5ArmyH25army_merge_refusal_reasonEPS_:t + 0x0 as T:T47cb00@src/eng/47cb00_cls7_tu_47cb00.cpp");
    int s = 0;
    if (o == 0 || o == this || o->owner != owner)
        return 0;
    if (((ArmyUnit *)this)->army_is_prisoner() == 0 && ((ArmyUnit *)o)->army_is_prisoner() == 0) {
        int a = ((ArmyUnit *)this)->army_count_boats() + ((ArmyUnit *)o)->army_count_boats();
        if (a > 3)
            return 3;
        int b = ((ArmyUnit *)o)->army_count_champions();
        b += ((ArmyUnit *)this)->army_count_champions();
        if (b > 3)
            return 4;
        if (unit_count - b - a + o->unit_count > 9)
            return 5;
        if (a > 0 && b > a)
            return 6;
        Entity *u = g_state.find(f5b4, 0);
        Entity *v = g_state.find(o->f5b4, 0);
        if (u != 0)
            s = ( lom_cld ( 8 , & PF(u, int, 152 ) ));
        if (v != 0)
            s += PF(v, int, 152);
        if (s > 3)
            return 10;
        if (u != 0 && v != 0 && ((EngUnit *)u)->orig_owner != ((EngUnit *)v)->orig_owner)
            return 7;
        if (a > 0 && a * 3 < s - b - a + unit_count + o->unit_count)
            return 8;
        if (((ArmyUnit *)this)->army_tu_4155c0() != 0 && ((ArmyUnit *)o)->army_tu_4155c0() != 0)
            return -1;
        return 9;
    }
    s = 1;
    if (((ArmyUnit *)this)->army_is_prisoner() != 0 && ((ArmyUnit *)o)->army_is_prisoner() != 0)
        s = 2;
    return s;
}
