#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#endif
extern "C" void *memcpy(void *, const void *, unsigned);
#pragma intrinsic(memcpy)
extern int army_changed_proc, g_5a7bf8;
struct D4Army : ArmyC {
    void army_reorder_unit_slot(int from, int to);
};
void D4Army::army_reorder_unit_slot(int from, int to)
{
    int dest = g_584610[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5785104 + lom_ix(from) * 4) - 5817656) / 4)];
    struct { int tgt; int nx; } L;
    int k = to;
    if (to < 32) {
        int *p = &g_584610[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5785104 + lom_ix(to) * 4) - 5817656) / 4)];
        do {
            if (*p != -1)
                goto found;
            p++;
            k++;
        } while (LOM_P2I(p) < LOM_P2I(g_584690));
        goto nf;
    found:
        L.tgt = g_584610[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5785104 + lom_ix(k) * 4) - 5817656) / 4)];
    nf:;
    }
    ArmyC tmp;
    int n = unit_count;
    if (n > 0)
#ifdef __LP64__
        for (int i = 0; i < n; i++)
            lom_urow_copy(&tmp.slots[i], &slots[i], 1);
#else
        memcpy(tmp.slots, slots, (n * 19 & 0x3fffffff) << 2);
#endif
    SlotM6 *src;
    int di;
    SlotM6 *dst;
    if (L.tgt == -1) {
        for (int i = dest; i < unit_count - 1; i++)
#ifdef __LP64__
            lom_urow_copy(&slots[i], &slots[i + 1], 1);
#else
            slots[i] = slots[i + 1];
#endif
        src = &tmp.slots[dest];
        di = unit_count * 0x4c + 0x78;
        dst = &slots[unit_count - 1];
    } else {
        if (dest < L.tgt) {
            int i = dest;
            if (i < unit_count) {
                do {
                    L.nx = i + 1;
                    if (L.nx == L.tgt)
                        break;
#ifdef __LP64__
                    lom_urow_copy(&slots[i], &slots[i + 1], 1);
#else
                    slots[i] = slots[i + 1];
#endif
                    i = L.nx;
                } while (i < unit_count);
            }
            src = &tmp.slots[dest];
            L.tgt = i;
        } else {
            if (L.tgt < dest) {
                int c = dest - L.tgt;
                SlotM6 *q = &slots[dest];
                do {
                    c--;
#ifdef __LP64__
                    lom_urow_copy(q, &q[-1], 1);
#else
                    *q = q[-1];
#endif
                    q--;
                } while (c != 0);
            }
            src = &tmp.slots[dest];
        }
        di = L.tgt * 0x4c + 0xc4;
        dst = &slots[L.tgt];
    }
#ifdef __LP64__
    lom_urow_copy(dst, src, 1);
#else
    *(SlotM6 *)((char *)this + di) = *src;
#endif
    for (int i = 0; i < unit_count; i++) {
#ifdef __LP64__
        long *w = (long *)((char *)&tmp.slots[i] + (56));
        w[0] = 0;
        w[1] = 0;
        w[2] = 0;
        void **r = lom_uref(&tmp.slots[i], 0x14);
        r[0] = 0;
        r[1] = 0;
        r[2] = 0;
#else
        int *w = (int *)&tmp.slots[i];
        w[5] = 0;
        w[6] = 0;
        w[7] = 0;
#endif
    }
    tmp.unit_count = 0;
    vslot11();
    if (f48 == g_5a7d90[local_player_record_index].f0 && (((unsigned char *)this)[(96)] & 0x20) != 0)
        game_script_vm->f4d05e0(army_changed_proc, LOM_GPAY(g_5a7bf8));
}
