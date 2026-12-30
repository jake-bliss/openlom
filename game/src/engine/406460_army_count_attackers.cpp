#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/c_g1bt.h"
struct G1AT64B {
    int f405a30(int) __asm__("__ZN5G1AF22goEi");
    int f405a10(int) __asm__("__ZN5G1AF12goEi");
};
int __stdcall army_count_attackers(int id)
{
    Entity *a = g_state.find(id, 0);
    if (a != 0 && ((G1BT *)a)->combat_unit_blocked_flags_407d50() == 0) {
        int hi = g_state.map.table.max_used;
        int lo = g_state.map.table.first_dynamic;
        int n = 0;
        for (int i = lo; i <= hi; i++) {
            Entity *e = g_state.map.table.get(i);
            if (e != 0 && e->class_id == 0 && e->owner != a->owner && ((G1BT *)e)->combat_unit_blocked_flags_407d50() == 0) {
                G1AT64B *s = (G1AT64B *)((char *)e + (200));
                if (s->f405a30(id) != 0 || s->f405a10(id) != 0) n++;
            }
        }
        return n;
    }
    return 0;
}
