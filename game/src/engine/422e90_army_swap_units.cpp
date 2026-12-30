extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
extern "C" void *memmove(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#endif
extern GameScript *game_script_vm;
extern int local_player_record_index;
extern int army_changed_proc;
extern int g_5a7bf8;
int G1CArmyC::army_swap_units(int a, int b)
{
    if (a < 0 || b < 0 || a == b || a >= unit_count || b >= unit_count)
        return 0;
    G1CSlotL *pa = (G1CSlotL *)&slots[a];
    G1CSlotL tmp = *pa;
    G1CSlotL *pb = (G1CSlotL *)&slots[b];
#ifdef __LP64__
    lom_urow_copy(pa, pb, 1);
    lom_urow_copy(pb, &tmp, 1);
#else
    *pa = *pb;
    *pb = tmp;
#endif
    *(long *)&tmp.w[(10)] = 0;
    *(long *)&tmp.w[(12)] = 0;
    *(long *)&tmp.w[(8)] = 0;
    vslot11();
    if (owner == g_5a7d90[local_player_record_index].f0 && (flags & 0x20) != 0) {
        game_script_vm->exec_checked(army_changed_proc, LOM_GPAY(g_5a7bf8), 0);
    }
    return 1;
}
