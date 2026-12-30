extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders_script.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
extern GameScript *game_script_vm;
extern int army_changed_proc, g_5a7bf8, local_player_record_index;
extern Rec1k g_rec_5a7d90[];
struct ArmyT : ArmyUnit {
    int army_split_units(unsigned mask, int *out);
};
int ArmyT::army_split_units(unsigned mask, int *out)
{
    int n = 0;
    unsigned m = mask;
    *out = -1;
    int cnt = unit_count;
    if (cnt > 0) {
        int c = cnt;
        do {
            if (m & 1)
                n++;
            m >>= 1;
        } while (--c);
    }
    if (n == cnt || n == 0)
        return 0;
    ArmyA *e = (ArmyA *)new ArmyC;
    g_state.map.insert_entity((Entity *)e, location);
    flags &= 0xffffefff;
    e->flags &= 0xffffefff;
    flags &= 0x9fffffff;
    f5cc = 0;
    e->flags &= 0x9fffffff;
    e->army().f5cc = 0;
    lom_cst(8, &(PF(e, int, 136)),  ((lom_cld(8, &PF(this, int, 136)))));
    lom_cst(8, &(e->owner),  ((lom_cld(8, &owner))));
    lom_cst(8, &(e->army().f5b0),  ((lom_cld(8, &f5b0))));
    e->army().f5b4 = f5b4;
    e->army().f5b8 = f5b8;
    PF(e, int, 2384) = f5bc;
    PF(e, int, 2388) = f5c0;
    PF(e, int, 2392) = f5c4;
    PF(e, char, 2396) = f5c8;
    int k = 0;
    m = mask;
    if (unit_count > 0) {
        int *q = &slots[0].w[(12)];
        do {
            if ((m & 1) == 0) {
                Entity *t = g_state.map.table.find_transient(id, k);
                Slot4c *sp = (Slot4c *)(q - (12));
                e->slots[e->unit_count] = *sp;
                if (t) {
                    lom_cst(8, &(PF(t, int, 136)),  (lom_cld(8, &(e->id))));
                    lom_cst(8, &(t->owner),  (lom_cld(8, &(e->unit_count))));
                }
                e->unit_count++;
                q[(-2)] = 0;
                lom_cst(8, &(q[0]),  (0));
                q[(-4)] = 0;
                lom_cst(8, &(sp->w[0]),  (-1));
            }
            m >>= 1;
            q += (30);
            k++;
        } while (k < unit_count);
    }
    int total = unit_count;
    int i = 0;
    int kk = 0;
    Slot4c *p = &slots[0];
    if (total > 0) {
        do {
            if (p->w[0] < 0) {
                int t = i + 1;
                Slot4c *r = p;
                if (t < unit_count) {
                    do {
                        *r = r[1];
                        t++;
                        r++;
                    } while (t < unit_count);
                }
                unit_count--;
                Slot4c *last = &slots[unit_count];
                lom_cst(8, &(last->w[(10)]),  (0));
                lom_cst(8, &(last->w[(12)]),  (0));
                lom_cst(8, &(last->w[(8)]),  (0));
            } else {
                if (kk != i) {
                    Entity *t2 = g_state.map.table.find_transient(id, kk);
                    if (t2)
                        lom_cst(8, &(t2->owner),  (i));
                }
                i++;
                p++;
            }
            kk++;
        } while (kk < total);
    }
    int s = g_rec_5a7d90[local_player_record_index].state;
    if (owner == s && (flags & 0x20))
        game_script_vm->exec_checked(army_changed_proc, LOM_GPAY(g_5a7bf8), 0);
    else if (e->owner == s && (e->flags & 0x20))
        game_script_vm->exec_checked(army_changed_proc, LOM_GPAY(g_5a7bf8), 0);
    vslot11();
    e->vslot11();
    *out = lom_cld(8, &(e->id));
    return 1;
}
