#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap7.h"

#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/uslot.h"
void G9Sc::map_region_add_army_strength(char *e)
{LOM_UNSHIFTED("src/eng/4c5370_map_region_add_army_strength.cpp: view unknown step: V:__ZN4G9Sc28map_region_add_army_strengthEPc:pv:103022@src/eng/4c5370_map_region_add_army_strength.cpp + 0x0 as T:D2Pq@src/eng/522080_ev_pop_522080.cpp");
    int idx = 0;
    if (*(int *)(e + (144)) >= 0 && *(int *)(e + (144)) < 16) {
        int n = 0;
        if (LOM_UCOUNT(e) > 0) {
            int *pv = (int *)(e + (400));
            do {
                int pl = LOM_UREALID(e);
                int v;
                if ((pv[(12)] & 8U) != 0) {
                    lom_cst(8, &(pv[(12)]),  (pv[(12)] & 0xfffffff7));
                    char *p = ((G9En *)((char *)(pv) - (0 - lom_cm(lom_offmap7_v, lom_offmap7_s, 7, 0 - lom_ix(lom_slot_in(8))))))->f521e00();
                    if (p == 0) {
                        *pv = 1;
                        v = 1;
                    } else {
                        G9P2 t = *(G9P2 *)(p + (344));
                        if ((char)t.lo != 6 || (t.lo & 0x100) != 0) {
                            *pv = 1;
                            v = 1;
                        } else {
                            v = ((G9En *)((char *)(pv) - (0 - lom_cm(lom_offmap7_v, lom_offmap7_s, 7, 0 - lom_ix(lom_slot_in(8))))))->f522080(p, pl, idx);
                        }
                    }
                } else {
                    v = *pv;
                }
                pv += (30);
                n += v;
                idx++;
            } while (idx < LOM_UCOUNT(e));
        }
        *(int *)((char *)this + *(int *)(e + (144)) * 4 + 96) = *(int *)((char *)this + *(int *)(e + (144)) * 4 + 96) + n;
        if ((*(unsigned *)(e + (168)) & 0x100000) != 0) {
            int *q = (int *)((char *)this + *(int *)(e + (144)) * 4 + 288);
            *q = *q + n;
            return;
        }
        int *r = (int *)((char *)this + *(int *)(e + (144)) * 4 + 224);
        if ((*(unsigned *)(e + (168)) & 0x80000) == 0)
            r = (int *)((char *)this + *(int *)(e + (144)) * 4 + 160);
        *r = *r + n;
    }
}
