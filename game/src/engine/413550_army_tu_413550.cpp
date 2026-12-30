extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
extern "C" void *memmove(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders_script.h"
#include "../../include/lom/types/army_unit.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#endif
extern "C" double __cdecl cos(double);
extern "C" double __cdecl sin(double);
#pragma intrinsic(cos, sin)
extern const double g_54d410;
extern const double g_54d418;
extern const double g_54d420;
extern int g_5af140;
extern int local_player_record_index;
extern Rec1k g_rec_5a7d90[];
struct ImpBlk {
    int w[4];
    char lom_gap_0[16]; void *o[4];
    unsigned w20;
};
struct __attribute__((aligned(8))) Sl413 {
    char b[0x4c];
    void *unit_get_figure_group() __asm__("__ZN5G12Sl21unit_get_figure_groupEv");
    void f521e00() __asm__("__ZN5G11Id20unit_type_get_recordEv");
    int f521e30() __asm__("__ZN5G11Id16unit_type_is_airEv");
    int f521e50() __asm__("__ZN5G11Id10bit_521e50Ev");
char lom_gap_0[44]; };
struct Rc413 {
    char p00[0x2c];
    int a2c[1];
};
struct Dg413 { void f4c8bb0(int *, int *) __asm__("__ZN4Self29region_map_largest_area_sizesEPiS0_"); };
struct Xf413 { void f51ab30(int, int, int, int) __asm__("__ZN7E4GBase3v10Eiiii"); };
extern Xf413 g_5876d0;
extern "C" int __cdecl f45a160(int, int, int, int *, int *) __asm__("__Z18army_helper_45a160iiiPiS_");
struct ArmyCp {
    Blk44 base;
    int f44; char lom_gap_0[4]; int  f48; char lom_gap_1[4]; int  unit_count; char lom_gap_2[4]; int  f50; char lom_gap_3[4]; int  f54; char lom_gap_4[4]; int  f58; char lom_gap_5[4]; int  f5c; int  f60; int  f64;
    Blk58 blk68;
    int fc0;
    Blk4c slots[15];
    int f538; char lom_gap_6[4]; int  f53c; int  f540; int  f544; int  f548; int  f54c; int  f550; int  f554; int  f558;
    Blk0c blk55c;
    ImpBlk blk568;
    int f58c; char lom_gap_7[4]; int  f590; int  f594; int  f598; char lom_gap_8[4]; int  f59c; int  f5a0; int  f5a4; int  f5a8;
    char f5ac;
    char lom_gap_9[7]; int f5b0; char lom_gap_10[4]; int  f5b4; int  f5b8; int  f5bc; int  f5c0; int  f5c4;
    char f5c8;
    int f5cc;
    char f5d0;
    int f5d4;
    char f5d8;
};
struct An413 : ArmyC {
};
struct __attribute__((aligned(8))) A413 {
    char p00[0xc];
    char lom_gap_0[12]; int f0c;
    char lom_gap_1[4]; int f10;
    char lom_gap_2[4]; char p14[0x30];
    char lom_gap_3[48]; int f44;
    char lom_gap_4[4]; int f48;
    char lom_gap_5[4]; int k4c;
    Map *map_get() __asm__("__ZN4G9Ct7map_getEv");
    int f4141f0(int *, int *) __asm__("__ZN5ArmyD16army_dims_4141f0EPiS0_");
    int f4154a0() __asm__("__ZN5ArmyH16army_count_boatsEv");
    void army_tu_413550();
};
inline void cp413(ArmyCp *d, const ArmyCp *s)
{
    d->base = s->base;
    lom_cst(8, &(d->base.d[(22)]),  (0));
    lom_cst(8, &(d->f44),  (lom_cld(8, &(s->f44))));
    lom_cst(8, &(d->f48),  (lom_cld(8, &(s->f48))));
    lom_cst(8, &(d->unit_count),  (lom_cld(8, &(s->unit_count))));
    lom_cst(8, &(d->f50),  (lom_cld(8, &(s->f50))));
    lom_cst(8, &(d->f54),  (lom_cld(8, &(s->f54))));
    lom_cst(8, &(d->f58),  (lom_cld(8, &(s->f58))));
    d->f5c = s->f5c;
    d->f60 = s->f60;
    d->f64 = s->f64;
    d->blk68 = s->blk68;
    d->fc0 = s->fc0;
    for (int i = 0; i < 15; i++)
        d->slots[i] = s->slots[i];
    lom_cst(8, &(d->f538),  (lom_cld(8, &(s->f538))));
    d->f53c = s->f53c;
    d->f540 = s->f540;
    d->f544 = s->f544;
    d->f548 = s->f548;
    d->f54c = s->f54c;
    d->f550 = s->f550;
    d->f554 = s->f554;
    d->f558 = s->f558;
    d->blk55c = s->blk55c;
    d->blk568 = s->blk568;
    lom_cst(8, &(d->f58c),  (lom_cld(8, &(s->f58c))));
    d->f590 = s->f590;
    d->f594 = s->f594;
    lom_cst(8, &(d->f598),  (lom_cld(8, &(s->f598))));
    d->f59c = s->f59c;
    d->f5a0 = s->f5a0;
    d->f5a4 = s->f5a4;
    d->f5a8 = s->f5a8;
    d->f5ac = s->f5ac;
    lom_cst(8, &(d->f5b0),  (lom_cld(8, &(s->f5b0))));
    d->f5b4 = s->f5b4;
    d->f5b8 = s->f5b8;
    d->f5bc = s->f5bc;
    d->f5c0 = s->f5c0;
    d->f5c4 = s->f5c4;
    d->f5c8 = s->f5c8;
    d->f5cc = s->f5cc;
    d->f5d0 = s->f5d0;
    d->f5d4 = s->f5d4;
    d->f5d8 = s->f5d8;
}
#ifdef __LP64__
struct G2dNode;
struct G2dRec { lom_iptr vt; int kind; char lom_gap_0[4]; int f8; char lom_gap_1[4]; int fc; char lom_gap_2[4]; int f10; };
struct G2dK3 : G2dRec { int cnt[12]; G2dNode *head[6]; int ncols; };
#endif
void A413::army_tu_413550()
{
    volatile int tot = 0;
    int i, j, k;
    for (i = 0; i < k4c; i++) {
        int n = 1;
        Rc413 *r = (Rc413 *)((Sl413 *)((char *)this + (384)) + i)->unit_get_figure_group();
        if (r)
            n = PF(r, int, 136);
        tot += n;
    }
    Map *pm = map_get();
    int half = pm->lw >> 1;
    map_get();
    double rot = (double)((f44 + 2) & 7) * g_54d410;
    int hq = half - 1;
    volatile double d30 = (double)g_5af140;
    d30 = (double)hq;
    int w50, w4c;
    ((Dg413 *)&region_map)->f4c8bb0(&w4c, &w50);
    int ax, bx;
    f4141f0(&ax, &bx);
    int mid = k4c / 2;
    int cnt = 0;
    int hasq = 0;
    if (f4154a0() > 0)
        hasq = 1;
    for (j = 0; j < k4c; j++) {
#ifdef __LP64__
        char *sl = lom_urow(this, j);
#else
        int *e = (int *)this + j * 0x13;
        int *sl = e + 0x31;
#endif
        ((Sl413 *)sl)->f521e00();
        Rc413 *rec = (Rc413 *)((Sl413 *)sl)->unit_get_figure_group();
        int nc;
        if (rec)
            nc = PF(rec, int, 136);
        else
            nc = 1;
        int *wp = 0;
        if (rec)
            wp = (int *)((char *)rec + (88));
        for (k = 0; k < nc; k++, wp++) {
            ArmyC *n = new ArmyC;
            if (n) {
                ArmyCp *q = (ArmyCp *)n;
                cp413(q, (ArmyCp *)this);
                q->f5ac = (char)j;
                int *np = (int *)n;
                lom_cst(8, &(np[(20)]),  (-1));
                lom_cst(8, &(np[(30)]),  (0));
                lom_cst(8, &(np[(38)]),  (1));
#ifdef __LP64__
                char *first = lom_urow(np, 0);
                lom_urow_copy(first, sl, 1);
                for (i = 1; i < k4c; i++) {
                    *lom_uref(lom_urow(np, i), 0x18) = 0;
                    *lom_uref(lom_urow(np, i), 0x1c) = 0;
                    *lom_uref(lom_urow(np, i), 0x14) = 0;
                }
                if (rec == 0) {
                    *lom_uword(first, 4) = *lom_uword(sl, 4);
                } else {
                    *lom_uword(first, 4) = ((G2dK3 *)rec)->cnt[k * 2];
                    *lom_uref(first, 0x18) = ((G2dK3 *)rec)->head[k];
                    *lom_uref(first, 0x14) = 0;
                    if (k > 0)
                        *lom_uref(first, 0x1c) = 0;
                }
#else
                *(Blk4c *)(np + 0x31) = *(Blk4c *)sl;
                int *z = np + 0x4b;
                for (i = 1; i < k4c; i++) {
                    z[-1] = 0;
                    z[0] = 0;
                    z[-2] = 0;
                    z += 0x13;
                }
                if (rec == 0) {
                    np[0x32] = e[0x32];
                } else {
                    np[0x32] = wp[-6];
                    np[0x37] = *wp;
                    np[0x36] = 0;
                    if (k > 0)
                        np[0x38] = 0;
                }
#endif
                lom_cst(8, &(np[(40)]),  (0));
                int *px = &f0c;
                int *py = &f10;
                lom_cst(8, &(*px),  (ax));
                lom_cst(8, &(*py),  (bx));
                f45a160(j - mid, k, np[(34)], px, py);
                int r;
                if (((Sl413 *)(np + (96)))->f521e30()) {
                    r = ((ArmyUnit *)np)->army_nearest_free_loc(map_get()->loc_index(*px, *py));
                } else {
                    if (((Sl413 *)(np + (96)))->f521e50())
                        r = ((ArmyUnit *)np)->army_tu_413500(map_get()->loc_index(*px, *py), 1, w4c - 2);
                    else
                        r = ((ArmyUnit *)np)->army_tu_413500(map_get()->loc_index(*px, *py), 0, w50 - 2);
                }
                lom_cst(8, &(np[(14)]),  (r));
                map_get()->insert_entity_2(n, r);
                if (j == 0 && g_rec_5a7d90[local_player_record_index].state == f48) {
                    int sy = (int)(sin(rot) * g_54d418);
                    int cy = (int)(cos(rot) * g_54d420);
                    g_5876d0.f51ab30(ax, bx, 0x140 - cy, 0xc0 - sy);
                }
                cnt++;
                if (hasq && ((Sl413 *)(np + (96)))->f521e50())
                    np[(24)] |= 0x10000000;
            }
        }
    }
}
