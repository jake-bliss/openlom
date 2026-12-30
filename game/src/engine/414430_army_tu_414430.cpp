#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#endif
extern char g_579458[], combat_attacker_army[], combat_defender_army[], player_table[];
extern "C" void *memcpy(void *, const void *, unsigned) __asm__("_lom_crt_memcpy");
#pragma intrinsic(memcpy)
void *__cdecl operator new(__SIZE_TYPE__, const char *, int, int);
struct ArmyS;

extern char str_storm_h_path_lomse[];
struct SQ {
    void f521e00() __asm__("__ZN5G11Id20unit_type_get_recordEv");
    char *unit_get_figure_group() __asm__("__ZN5G12Sl21unit_get_figure_groupEv");
};
struct MapZ {
    Map *map_get() __asm__("__ZN4G9Ct7map_getEv");
};
struct ArmyS : ArmyUnit {
    void army_tu_414430();
    void f415c20(LOM_VPI, int) __asm__("__ZN5ArmyV15army_sort_slotsEP2PTi");
    Map *map() { return ((MapZ *)this)->map_get(); }
};
void ArmyS::army_tu_414430()
{
    int n = 0;
    int pl = LOM_LINKIDX(get_link());
    char *P = (pl >= n && pl < 16) ? (char *)player_table + ((lom_ix(pl * 7556) - 0) / 7556 * 8384 + 0) : 0;
    if (P != (char *)n && (PF(P, char, 5920) & 2)) {
        f415c20(0, -1);
        ArmyA *ga = (ArmyA *)combat_attacker_army;
        if (owner == LOM_LINKIDX(ga->get_link()) && unit_count > 0) {
            int i = 0;
            do {
                ga->slots[i] = slots[i];
                i++;
            } while (i < unit_count);
        }
        ArmyA *gb = (ArmyA *)combat_defender_army;
        if (owner == LOM_LINKIDX(gb->get_link()) && unit_count > 0) {
            int j = 0;
            do {
                gb->slots[j] = slots[j];
                j++;
            } while (j < unit_count);
        }
    }
    int m;
    for (m = 0; m < unit_count; m++) {
        char *s = ((SQ *)&slots[m])->unit_get_figure_group();
        int k = 1;
        if (s)
            k = PF(s, int, 136);
        n += k;
    }
    int ox, oy;
    ((ArmyUnit *)this)->army_turn_4142e0(&ox, &oy);
    int created = 0;
    ((Entity *)g_579458)->army_zero64();
    ((ArmyUnit *)this)->army_layout_unit_groups();
    int si;
    for (si = 0; si < unit_count; si++) {
        Slot4c *sl = &slots[si];
        ((SQ *)sl)->f521e00();
        char *s = ((SQ *)sl)->unit_get_figure_group();
        int cnt = s ? PF(s, int, 136) : 1;
        int j;
        char *q = s + (88);
        for (j = 0; j < cnt; j++, q += (8)) {
            ArmyC *ec = new ArmyC;
            ArmyS *e = (ArmyS *)ec;
            if (e) {
                *(Blk44 *)e = *(Blk44 *)this;
                lom_cst(8, &(e->f2c),  (0));
                lom_cst(8, &(PF(e, int, 136)),  ((lom_cld(8, &PF(this, int, 136)))));
                lom_cst(8, &(e->owner),  ((lom_cld(8, &owner))));
                lom_cst(8, &(e->unit_count),  ((lom_cld(8, &unit_count))));
                lom_cst(8, &(e->f50),  ((lom_cld(8, &f50))));
                lom_cst(8, &(e->f54),  ((lom_cld(8, &f54))));
                lom_cst(8, &(PF(e, int, 176)),  ((lom_cld(8, &PF(this, int, 176)))));
                e->f5c = f5c;
                e->f60 = f60;
                e->f64 = f64;
                *(Blk58 *)((char *)e + (200)) = *(Blk58 *)((char *)this + (200));
                PF(e, int, 376) = PF(this, int, 376);
                int c;
                for (c = 0; c < 15; c++)
                    e->slots[c] = slots[c];
                lom_cst(8, &(e->f538),  ((lom_cld(8, &f538))));
                e->f53c = f53c;
                e->f540 = f540;
                e->f544 = f544;
                e->f548 = f548;
                e->f54c = f54c;
                e->f550 = f550;
                e->f554 = f554;
                e->f558 = f558;
                lom_cst(8, &(e->f55c),  ((lom_cld(8, &f55c))));
                lom_cst(8, &(e->f560),  ((lom_cld(8, &f560))));
                lom_cst(8, &(e->f564),  ((lom_cld(8, &f564))));
                memcpy((char *)e + (2248), (char *)this + (2248), (72));
                PF(e, void *, 2320) = PF(this, void *, 2320);
                e->f590 = f590;
                e->f594 = f594;
                PF(e, void *, 2336) = PF(this, void *, 2336);
                e->f59c = f59c;
                e->f5a0 = f5a0;
                e->f5a4 = f5a4;
                e->f5a8 = f5a8;
                e->f5ac = f5ac;
                lom_cst(8, &(e->f5b0),  ((lom_cld(8, &f5b0))));
                e->f5b4 = f5b4;
                e->f5b8 = f5b8;
                e->f5bc = f5bc;
                e->f5c0 = f5c0;
                e->f5c4 = f5c4;
                e->f5c8 = f5c8;
                PF(e, int, 2400) = PF(this, int, 2400);
                e->f5d0 = f5d0;
                e->f5d4 = f5d4;
                e->f5d8 = f5d8;
                e->f5ac = (char)si;
                lom_cst(8, &(e->id),  (-1));
                lom_cst(8, &(PF(e, int, 120)),  (0));
                lom_cst(8, &(e->unit_count),  (1));
                e->slots[0] = *sl;
                int b;
                for (b = 1; b < unit_count; b++) {
#ifdef __LP64__
                    *lom_uref(lom_urow(e, b), 0x14) = 0;
                    *lom_uref(lom_urow(e, b), 0x18) = 0;
                    *lom_uref(lom_urow(e, b), 0x1c) = 0;
#else
                    PF(e, int, 0xc4 + 0x4c * b + 0x14) = 0;
                    PF(e, int, 0xc4 + 0x4c * b + 0x18) = 0;
                    PF(e, int, 0xc4 + 0x4c * b + 0x1c) = 0;
#endif
                }
                if (s == 0) {
                    PF(e, int, 392) = sl->w[( 2 )];
                } else {
                    PF(e, int, 392) = PF(q, int, -48);
                    lom_cst(8, &(PF(e, int, 424)),  ((lom_cld(8, &PF(q, int, 0)))));
                    lom_cst(8, &(PF(e, int, 416)),  (0));
                    if (j > 0)
                        lom_cst(8, &(PF(e, int, 432)),  (0));
                }
                lom_cst(8, &(e->f50),  (0));
                int x = ox, y = oy;
                int u, v;
                ((ArmyUnit *)this)->army_unit_index_to_group_position(si, &v, &u, 0);
                ((Entity *)g_579458)->army_helper_45a260(si, v, u, PF(e, int, 136), &x, &y);
                lom_cst(8, &(e->location),  (((ArmyUnit *)e)->army_nearest_free_loc(map()->loc_index(x, y))));
                map()->insert_entity(e, e->location);
                created++;
            }
        }
    }
}
