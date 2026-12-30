extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
 
 
 
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/army_unit.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#endif
extern char combat_attacker_army[];
extern char combat_defender_army[];
extern char player_table[];
struct B10bSQ {
    void f521e00() __asm__("__ZN5G11Id20unit_type_get_recordEv");
    char *unit_get_figure_group() __asm__("__ZN5G12Sl21unit_get_figure_groupEv");
    int f521e30() __asm__("__ZN5G11Id16unit_type_is_airEv");
    int f521e50() __asm__("__ZN5G11Id10bit_521e50Ev");
};
struct B10bMapZ {
    Map *map_get() __asm__("__ZN4G9Ct7map_getEv");
};
struct B10bLoB {
    void f4c8bb0(int *a, int *b) __asm__("__ZN4Self29region_map_largest_area_sizesEPiS0_");
};
struct B10bView {
    void f51ab30(int x, int y, int a, int b) __asm__("__ZN7E4GBase3v10Eiiii");
};
extern B10bView g_5876d0;
extern Entity g_579458;
extern int g_5af140;
extern const double g_54d410;
extern const double g_54d418;
extern const double g_54d420;
extern "C" double __cdecl cos(double);
extern "C" double __cdecl sin(double);
#pragma intrinsic(cos, sin)
struct B10bDep : ArmyUnit {
    void army_tu_413b30();
    void f415c20(LOM_VPI, int) __asm__("__ZN5ArmyV15army_sort_slotsEP2PTi");
    Map *map() { return ((B10bMapZ *)this)->map_get(); }
};
void B10bDep::army_tu_413b30()
{
    volatile int n = 0;
    lom_iptr pl = LOM_LINKINT(get_link());
    char *P = (pl >= 0 && pl < 16) ? (char *)&player_table + ((lom_ix(pl * 7556) - 0) / 7556 * 8384 + 0) : 0;
    if (P != 0 && (PF(P, char, 5920) & 2)) {
        f415c20(0, -1);
        ArmyA *ga = (ArmyA *)&combat_attacker_army;
        if (owner == LOM_LINKIDX(ga->get_link()) && unit_count > 0) {
            int i = 0;
            do {
                ga->slots[i] = slots[i];
                i++;
            } while (i < unit_count);
        }
        ArmyA *gb = (ArmyA *)&combat_defender_army;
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
        char *s = ((B10bSQ *)&slots[m])->unit_get_figure_group();
        int k = 1;
        if (s)
            k = PF(s, int, 136);
        n += k;
    }
    int half = map()->lw >> 1;
    map();
    int r = half - 1;
    double ang = ((PF(this, int, 136) + 2) & 7) * g_54d410;
    volatile double rad = g_5af140;
    rad = r;
    int fw, fh;
    ((B10bLoB *)&region_map)->f4c8bb0(&fw, &fh);
    int ox, oy;
    ((ArmyUnit *)this)->army_dims_4141f0_2(&ox, &oy);
    int created = 0;
    int marks = 0;
    if (((ArmyUnit *)this)->army_count_boats() > 0)
        marks = 1;
    g_579458.army_zero64();
    ((ArmyUnit *)this)->army_layout_unit_groups();
    int si;
    for (si = 0; si < unit_count; si++) {
        Slot4c *sl = &slots[si];
        ((B10bSQ *)sl)->f521e00();
        char *s = ((B10bSQ *)sl)->unit_get_figure_group();
        int cnt = s ? PF(s, int, 136) : 1;
        int j;
        char *q = s + (88);
        for (j = 0; j < cnt; j++, q += (8)) {
            ArmyC *ec = new ArmyC;
            B10bDep *e = (B10bDep *)ec;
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
                __builtin_memcpy((char *)e + (2224), (char *)this + (2224), (24));
                *(Blk24 *)((char *)e + (2248)) = *(Blk24 *)((char *)this + (2248));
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
                    *lom_uref(lom_urow(e, b), 0x18) = 0;
                    *lom_uref(lom_urow(e, b), 0x1c) = 0;
                    *lom_uref(lom_urow(e, b), 0x14) = 0;
#else
                    PF(e, int, 0xc4 + 0x4c * b + 0x18) = 0;
                    PF(e, int, 0xc4 + 0x4c * b + 0x1c) = 0;
                    PF(e, int, 0xc4 + 0x4c * b + 0x14) = 0;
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
                int *px = &pos_x;
                int *py = &pos_y;
                lom_cst(8, &(*px),  (ox));
                lom_cst(8, &(*py),  (oy));
                int u, v;
                ((ArmyUnit *)this)->army_unit_index_to_group_position(si, &v, &u, 0);
                g_579458.army_helper_45a260(si, v, u, PF(e, int, 136), px, py);
                int loc;
                if (((B10bSQ *)&e->slots[0])->f521e30())
                    loc = ((ArmyUnit *)e)->army_nearest_free_loc(map()->loc_index(*px, *py));
                else {
                    int w = ((B10bSQ *)&e->slots[0])->f521e50();
                    int r2 = (w ? fw : fh) - 2;
                    loc = ((ArmyUnit *)e)->army_tu_413500(map()->loc_index(*px, *py), w != 0, r2);
                }
                lom_cst(8, &(e->location),  (loc));
                map()->insert_obj(e, loc);
                if (si == 0 && owner == g_5a7d90[local_player_record_index].f0) {
                    int dy = (int)(sin(ang) * g_54d418);
                    int dx = (int)(cos(ang) * g_54d420);
                    g_5876d0.f51ab30(ox, oy, 0x140 - dx, 0xc0 - dy);
                }
                created++;
                if (marks && ((B10bSQ *)&e->slots[0])->f521e50())
                    e->flags |= 0x10000000;
            }
        }
    }
}
