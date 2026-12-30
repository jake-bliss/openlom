#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/c_g1bt.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#endif
struct G1AM66E : Map {
    int player_armies_strength(int owner);
};
int G1AM66E::player_armies_strength(int owner)
{
    int hi = table.max_used;
    int total = 0;
    for (int i = table.first_dynamic; i <= hi; i++) {
        Entity *e = g_state.map.table.get(i);
        int k = 0;
        if (e != 0 && e->class_id == 0 && e->owner == owner && ((G1BT *)e)->combat_unit_blocked_flags_407d50() == 0) {
            int sub = 0;
            if (PF(e, int, 152) > 0) {
#ifdef __LP64__
                char *row = lom_urow(e, 0);
                do {
                    int id = e->id;
                    int v;
                    if ((*lom_uword(row, 0x24) & 8U) != 0) {
                        *lom_uword(row, 0x24) &= ~8u;
                        G1ARec *r = ((G1ASlot *)row)->f521e00();
                        if (r == 0) {
                            *lom_uword(row, 8) = 1;
                            v = 1;
                        } else {
                            __int64 f = *(__int64 *)&r->f104;
                            if ((char)f != 6 || ((int)f & 0x100) != 0) {
                                *lom_uword(row, 8) = 1;
                                v = 1;
                            } else {
                                v = (int)((G1ASlot *)row)->f522080(r, id, k);
                            }
                        }
                    } else {
                        v = *lom_uword(row, 8);
                    }
                    row = lom_urow_step(row, 1);
                    sub += v;
                    k++;
                } while (k < PF(e, int, 152));
#else
                int *p = (int *)((char *)e + 0xcc);
                do {
                    int id = e->id;
                    int v;
                    if ((p[7] & 8U) != 0) {
                        p[7] &= ~8u;
                        G1ARec *r = ((G1ASlot *)(p - 2))->f521e00();
                        if (r == 0) {
                            *p = 1;
                            v = 1;
                        } else {
                            __int64 f = *(__int64 *)&r->f104;
                            if ((char)f != 6 || ((int)f & 0x100) != 0) {
                                *p = 1;
                                v = 1;
                            } else {
                                v = (int)((G1ASlot *)(p - 2))->f522080(r, id, k);
                            }
                        }
                    } else {
                        v = *p;
                    }
                    p += 0x13;
                    sub += v;
                    k++;
                } while (k < PF(e, int, 0x4c));
#endif
            }
            total += sub;
        }
    }
    return total;
}
