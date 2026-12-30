#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/army_order.h"
struct ArmyH : ArmyA {
    void army_helper_402a10(Entity *a);
};
#ifdef __LP64__
#include "../../include/lom/lp64.h"
#include "lom_enhanced.h"
extern char spell_table[];
struct LomSpellTable {
    int *f4efe80(int) __asm__("__ZN1T12cls4_get_recEi");
};
static int lom_location_spell(int id)
{
    int *rec = ((LomSpellTable *)&spell_table)->f4efe80(id);
    return rec && rec[6] == 0;
}
#endif
void ArmyH::army_helper_402a10(Entity *a)
{
    Entity *e = g_state.find(PF(this, int, 80), 0);
#ifdef __LP64__
    int at_cell = lom_fix(FIX_CREATE_ROCKS) && lom_location_spell(PF(this, int, 56));
    if (at_cell)
        e = 0;
#endif
    if (e != 0 && e != a && ((ArmyUnit *)a)->army_flag29_clear_506110(e)) {
        int d = g_state.map.direction(a->location, e->location);
        if (PF(a, int, 136) != d) {
            ((ArmyUnit *)a)->army_tu_4193e0_3(d);
            return;
        }
    }
#ifdef __LP64__
    if (at_cell || (e != 0 && ((ArmyUnit *)a)->army_flag29_clear_506110(e))) {
#else
    if (e != 0 && ((ArmyUnit *)a)->army_flag29_clear_506110(e)) {
#endif
        void *p = ((ArmyOrder *)this)->path;
        if (((ArmyUnit *)a)->army_can_cast_spell(p)) {
            ((ArmyUnit *)p)->order_apply_4f20e0();
            return;
        }
    }
    ((ArmyUnit *)this)->army_reset_order_to_idle(a);
}
