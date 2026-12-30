extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
#include "../../include/lom/types/c_G8Tn.h"
struct __attribute__((aligned(8))) It {
    int d[19];
char lom_gap_0[44]; };
struct Pl : G8Tn {
};
extern int local_player_record_index;
extern int army_changed_proc;
extern int g_5a7bf8;
extern GameScript *gp_5a7b78;
void f526300(void *) __asm__("__Z18army_helper_526300P7InfArmy");
struct ArmyH : ArmyUnit {
    int army_merge_into(ArmyH *o);
};
int ArmyH::army_merge_into(ArmyH *o)
{LOM_UNSHIFTED("src/eng/415940_army_merge_into.cpp: view unknown step: A:__ZN5ArmyH15army_merge_intoEPS_:0 + 0x0 as T:It@src/eng/415940_army_merge_into.cpp");
    if (((ArmyUnit *)this)->army_can_merge_with(o) == 0)
        return 0;
    g_state.map.table.drop_transients(id);
    int i = 0;
    if (unit_count > 0) {
        char *p = (char *)this + (432);
        do {
            ((It *)(USLOT(o, o->unit_count)))[0] = *(It *)(p - ( 48 ));
            *(long *)(p - (8)) = 0;
            lom_cst(8, &(*(int *)p),  (0));
            *(long *)(p - (16)) = 0;
            o->unit_count++;
            i++;
            p += (120);
        } while (i < unit_count);
    }
    lom_cst(8, &(unit_count),  (0));
    ((ArmyUnit *)o)->army_give_items_to_champion();
    ((ArmyUnit *)o)->army_sort_slots(0, -1);
    o->flags &= 0x9fffffff;
    o->f5cc = 0;
    g_state.fn_483be0(this);
    f526300(o);
    if ((o->flags & 0x80000) != 0 && o->f550 >= 0) {
        int own = o->owner;
        Pl *pl;
        if (own >= 0 && own < 16)
            pl = (Pl *)&g_state.players[own];
        else
            pl = 0;
        if (pl != 0)
            pl->army_helper_4bb120(o);
        if (o->owner == local_player_record_index)
            gp_5a7b78->exec_checked(army_changed_proc, LOM_GPAY(g_5a7bf8), 0);
    }
    return 1;
}
