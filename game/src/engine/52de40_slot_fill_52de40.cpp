#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
#include "../../include/lom/types/c_g1bt.h"
#include "../../include/lom/types/army_unit.h"
struct __attribute__((aligned(8))) D2Fu : G1BT {
    char p00[0x48];
    char lom_gap_0[72]; int f48;
    char lom_gap_1[4]; char p4c[0x5ac - 0x4c];
    char lom_gap_2[832]; char f5ac;
};
struct D2Fz {
    char p00[0x18];
    int slot[90];
    void __fastcall slot_fill();
};
void __fastcall D2Fz::slot_fill()
{
    int n = 0;
    int *p = slot;
    int cnt;
    int end;
    int start;
    do {
        if (((G12Cb *)&g_5aa12c)->f482ac0(*p, 0) == 0)
            break;
        n++;
        p += 3;
    } while (n < 0x1e);
    if (n < 0x1e) {
        int k;
        int i;
        start = map_entity_high_index;
        end = g_5ae998;
        if (n > 0) {
            k = 0;
            p = slot;
            i = n;
            do {
                D2Fu *u = (D2Fu *)((G12Cb *)&g_5aa12c)->f482ac0(*p, 0);
                if (u != 0 && end <= start) {
                    int *q = &slot[(i + 2) * 3 - 6];
                    int id = end;
                    do {
                        ArmyUnit *e = ((EntityTable *)&map_entity_table)->get_army(id);
                        if (e != 0 && e->class_id == 0 && u->combat_unit_blocked_flags_407d50() == 0 && e->owner == u->f48 && e->f5ac == u->f5ac) {
                            int j = 0;
                            if (i > 0) {
                                int *r = slot;
                                do {
                                    if (*r == e->id)
                                        goto next;
                                    j++;
                                    r += 3;
                                } while (j < i);
                            }
                            q[-1] = -1;
                            q[0] = lom_cld(8, &(e->id));
                            q[1] = -1;
                            i++;
                            q += 3;
                            e->flags |= 0x20;
                            e->f34 |= 2;
                            if (i > 0x1d)
                                return;
                        }
                    next:
                        id++;
                    } while (id <= start);
                }
                k++;
                p += 3;
            } while (k < n);
        }
    }
}
