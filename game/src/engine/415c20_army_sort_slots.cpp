extern "C" void *memmove(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#endif
extern "C" void *memcpy(void *, const void *, unsigned);
#pragma intrinsic(memcpy)
struct T3 {
    int a, b, c;
};
struct PT {
    int h;
    T3 e[15];
};
struct B45 {
    int d[45];
};
struct SQ {
    int f525fc0() __asm__("__ZN5G12Sl7f525fc0Ev");
    int f415470() __asm__("__ZN5ArmyH17unit_slot_is_boatEv");
};
struct ArmyV : ArmyA {
    void army_sort_slots(PT *p, int own);
};
void ArmyV::army_sort_slots(PT *p, int own)
{
    int ord[32];
    int i, j;
    for (j = 0; j < 32; j++)
        ord[j] = -1;
    for (i = 0; i < unit_count; i++) {
        SQ *s = (SQ *)&slots[i];
        if (s->f525fc0() != -1) {
            if (ord[0] < 0) {
                ord[0] = i;
                continue;
            }
            if (ord[5] < 0) {
                ord[5] = i;
                continue;
            }
            if (ord[10] < 0) {
                ord[10] = i;
                continue;
            }
            for (j = 14; j < 32; j++)
                if (ord[j] < 0)
                    goto st;
            continue;
        }
        if (s->f415470()) {
            if (ord[4] < 0) {
                ord[4] = i;
                continue;
            }
            if (ord[9] < 0) {
                ord[9] = i;
                continue;
            }
            if (ord[10] < 0) {
                ord[14] = i;
                continue;
            }
            for (j = 14; j < 32; j++)
                if (ord[j] < 0)
                    goto st;
            continue;
        }
        for (j = 1; j < 4; j++)
            if (ord[j] < 0)
                goto st;
        for (j = 6; j < 9; j++)
            if (ord[j] < 0)
                goto st;
        for (j = 11; j < 14; j++)
            if (ord[j] < 0)
                goto st;
        for (j = 14; j < 32; j++)
            if (ord[j] < 0)
                goto st;
        continue;
    st:
        ord[j] = i;
    }
    ArmyC tmp;
    PT buf;
    if (p)
        *(B45 *)&buf = *(B45 *)p;
    int m = 0;
    SlotM6 *dst = &tmp.slots[0];
    for (j = 0; j < 32; j++) {
        int v = ord[j];
        if (v >= 0) {
#ifdef __LP64__
            lom_urow_copy(dst, &slots[v], 1);
#else
            *dst = *(SlotM6 *)&slots[v];
#endif
            if (p) {
                int t;
                for (t = 0; t < 15; t++)
                    if (buf.e[t].a == v && buf.e[t].b == own)
                        break;
                if (t < 15)
                    p->e[t].a = m;
            }
            m++;
            dst++;
        }
    }
    for (i = 0; i < unit_count; i++) {
        slots[i] = *(Slot4c *)&tmp.slots[i];
        lom_cst(8, &((*(int *)((char *)(&tmp.slots[i]) + (32)))),  (0));
        lom_cst(8, &((*(int *)((char *)(&tmp.slots[i]) + (40)))),  (0));
        lom_cst(8, &((*(int *)((char *)(&tmp.slots[i]) + (48)))),  (0));
    }
}
