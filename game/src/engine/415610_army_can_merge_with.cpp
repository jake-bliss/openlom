#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/eng_unit.h"
struct ArmyH : ArmyUnit {
    int army_can_merge_with(ArmyH *o);
};
int ArmyH::army_can_merge_with(ArmyH *o)
{
    int s = 0;
    if (o != 0 && o != this && o->owner == owner) {
        if (((ArmyUnit *)this)->army_is_prisoner() == 0 && ((ArmyUnit *)o)->army_is_prisoner() == 0) {
            int a = ((ArmyUnit *)this)->army_count_boats() + ((ArmyUnit *)o)->army_count_boats();
            if (a > 3)
                return 0;
            int b = ((ArmyUnit *)o)->army_count_champions();
            b += ((ArmyUnit *)this)->army_count_champions();
            if (b > 3)
                return 0;
            if (unit_count - a - b + o->unit_count > 9)
                return 0;
            if (a > 0 && b > a)
                return 0;
            Entity *u = g_state.find(f5b4, 0);
            Entity *v = g_state.find(o->f5b4, 0);
            if (u != 0)
                s = ( lom_cld ( 8 , & PF(u, int, 152 ) ));
            if (v != 0)
                s += PF(v, int, 152);
            if (s > 3)
                return 0;
            if (u != 0 && v != 0 && ((EngUnit *)u)->orig_owner != ((EngUnit *)v)->orig_owner)
                return 0;
            if (a > 0 && a * 3 < s - a - b + unit_count + o->unit_count)
                return 0;
            if (((ArmyUnit *)this)->army_tu_4155c0() == 0)
                return 0;
            if (((ArmyUnit *)o)->army_tu_4155c0() != 0)
                return 1;
            return 0;
        }
        if (((ArmyUnit *)this)->army_is_prisoner() != 0)
            ((ArmyUnit *)o)->army_is_prisoner();
    }
    return 0;
}
