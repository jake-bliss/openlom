#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/lp64.h"
void G12St::unit_slot_release()
{LOM_UNSHIFTED("src/eng/4164e0_army_remove_slot.cpp: view unknown step: T:A6@src/eng/41a7d0_army_vslot6_41a7d0.cpp + 0x0 as A:__ZN5G12St17unit_slot_releaseEv:t");
    G12Nd *a = f18;
    G12N14 *b = f1c;
    f18 = 0;
    f1c = 0;
    if (a != 0 || b != 0) {
        for (G12Army *e = map_entity_table.f4fbed0(0); e != 0; e = map_entity_table.f4fbed0(LOM_PARG(e))) {
            for (int i = 0; i < 15; i++) {
                if (a != 0) {
                    for (G12Nd *x = e->slots[i].list; x != 0; x = x->next) {
                        G12Nd *y = a;
                        do {
                            y = y->next;
                        } while (y != 0);
                    }
                }
            }
        }
    }
    g_5d2f50.unit_effect_list_free_chain(a);
    if (b != 0) {
        G12N14 *t = b;
        while (t->next != 0)
            t = t->next;
        t->next = g_578818;
        g_578818 = b;
    }
    if (f14 != 0) {
        f14->v0(1);
        f14 = 0;
    }
}
