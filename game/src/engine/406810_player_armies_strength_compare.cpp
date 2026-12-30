#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap7.h"

#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/uslot.h"
struct G1AM68 : Map {
    int player_armies_strength_compare(int o1, int o2, int mul, int rev);
};
#define G1A_SLOTSUM() \
            int sub = 0; \
            if (PF(e, int, 0x4c) > 0) { \
                int *p = (int *)((char *)e + 0xcc); \
                do { \
                    int id = e->id; \
                    int v; \
                    if ((p[7] & 8U) != 0) { \
                        p[7] &= ~8u; \
                        G1ARec *r = ((G1ASlot *)LOM_UBACK(p, 8, (p - 2)))->f521e00(); \
                        if (r == 0) { \
                            *p = 1; \
                            v = 1; \
                        } else { \
                            __int64 f = *(__int64 *)&r->f104; \
                            if ((char)f != 6 || ((int)f & 0x100) != 0) { \
                                *p = 1; \
                                v = 1; \
                            } else { \
                                v = (int)((G1ASlot *)LOM_UBACK(p, 8, (p - 2)))->f522080(r, id, k); \
                            } \
                        } \
                    } else { \
                        v = *p; \
                    } \
                    p += 0x13; \
                    sub += v; \
                    k++; \
                } while (k < PF(e, int, 0x4c)); \
            }
int G1AM68::player_armies_strength_compare(int o1, int o2, int mul, int rev)
{LOM_UNSHIFTED("src/eng/406810_player_armies_strength_compare.cpp: view unknown step: V:__ZN6G1AM6830player_armies_strength_compareEiiii:p:53561@src/eng/406810_player_armies_strength_compare.cpp + 0x0 as T:D2Pq@src/eng/522080_ev_pop_522080.cpp"); LOM_UNSHIFTED("src/eng/406810_player_armies_strength_compare.cpp: view unknown step: V:__ZN6G1AM6830player_armies_strength_compareEiiii:p:54184@src/eng/406810_player_armies_strength_compare.cpp + 0x0 as T:D2Pq@src/eng/522080_ev_pop_522080.cpp");
    int hi = table.max_used;
    int t2 = 0;
    int t1 = 0;
    for (int i = table.first_dynamic; i <= hi; i++) {
        int k = 0;
        Entity *e = g_state.map.table.get(i);
        if (e != 0 && e->class_id == 0 && ((ArmyUnit *)e)->f407d50() == 0 && ((ArmyUnit *)e)->f420620() == 0) {
            if (e->owner == o1) {
                int sub = 0; if (PF(e, int, 152) > 0) { int *p = (int *)((char *)e + (400)); do { int id = e->id; int v; if ((p[(12)] & 8U) != 0) { p[(12)] &= ~8u; G1ARec *r = ((G1ASlot *)((char *)(p) - (0 - lom_cm(lom_offmap7_v, lom_offmap7_s, 7, 0 - lom_ix(lom_slot_in(8))))))->f521e00(); if (r == 0) { *p = 1; v = 1; } else { __int64 f = *(__int64 *)&r->f104; if ((char)f != 6 || ((int)f & 0x100) != 0) { *p = 1; v = 1; } else { v = (int)((G1ASlot *)((char *)(p) - (0 - lom_cm(lom_offmap7_v, lom_offmap7_s, 7, 0 - lom_ix(lom_slot_in(8))))))->f522080(r, id, k); } } } else { v = *p; } p += (30); sub += v; k++; } while (k < PF(e, int, 152)); }
                t1 += sub;
            } else if (e->owner == o2) {
                int sub = 0; if (PF(e, int, 152) > 0) { int *p = (int *)((char *)e + (400)); do { int id = e->id; int v; if ((p[(12)] & 8U) != 0) { p[(12)] &= ~8u; G1ARec *r = ((G1ASlot *)((char *)(p) - (0 - lom_cm(lom_offmap7_v, lom_offmap7_s, 7, 0 - lom_ix(lom_slot_in(8))))))->f521e00(); if (r == 0) { *p = 1; v = 1; } else { __int64 f = *(__int64 *)&r->f104; if ((char)f != 6 || ((int)f & 0x100) != 0) { *p = 1; v = 1; } else { v = (int)((G1ASlot *)((char *)(p) - (0 - lom_cm(lom_offmap7_v, lom_offmap7_s, 7, 0 - lom_ix(lom_slot_in(8))))))->f522080(r, id, k); } } } else { v = *p; } p += (30); sub += v; k++; } while (k < PF(e, int, 152)); }
                t2 += sub;
            }
        }
    }
    if (rev != 0) return t2 * mul <= t1;
    return t1 * mul <= t2;
}
