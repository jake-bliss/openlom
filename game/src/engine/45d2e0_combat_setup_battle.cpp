extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/script_push.h"
struct ImpBlk {
    int w[4];
    char lom_gap_0[16]; void *o[4];
    unsigned w20;
};
struct __attribute__((aligned(8))) UQ {
    int d[19];
    unsigned unit_is_leader() __asm__("__ZN5G12Sl14unit_is_leaderEv");
    void *f529140() __asm__("__ZN5G12Sl7f529140Ev");
    void f428720(int, int) __asm__("__ZN5G1DS322art_reapply_all_428720Eii");
char lom_gap_0[44]; };
struct AQ {
    Blk44 base;
    int f44; char lom_gap_0[4]; int  f48; char lom_gap_1[4]; int  unit_count; char lom_gap_2[4]; int  f50; char lom_gap_3[4]; int  f54; char lom_gap_4[4]; int  f58; char lom_gap_5[4]; int  f5c; int  f60; int  f64;
    Blk58 blk68;
    int fc0;
    UQ slots[15];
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
    void f4117f0(int) __asm__("__ZN5ArmyH14army_tu_4117f0Ej");
    void f411760() __asm__("__ZN5ArmyH14army_tu_411760Ev");
    void f410af0(int) __asm__("__ZN1S1fEj$f0ece2e6");
    void army_set_held_prisoner(AQ *) __asm__("__ZN5G8Ent22army_set_held_prisonerEPc");
    void army_restore_from_prisoner() __asm__("__ZN5G8Ent26army_restore_from_prisonerEv");
    void f4c23b0(AQ *) __asm__("__ZN5G8Ent7f4c23b0EPc");
    void army_make_prisoner_of(AQ *) __asm__("__ZN5G8Ent21army_make_prisoner_ofEPc");
    void f420630() __asm__("__ZN5ArmyH18army_eval_strengthEv");
    void army_exit_site() __asm__("__ZN8G1CArmyC14army_exit_siteEv");
    void f4225a0(void *, int) __asm__("__ZN2Ar15army_enter_siteEPS_i");
    void f415b10(AQ *, unsigned) __asm__("__ZN5ArmyH14army_tu_415b10EPS_i");
    void f415a60() __asm__("__ZN5ArmyH27army_give_items_to_championEv");
    int f413180(int) __asm__("__ZN5ArmyH21army_nearest_free_locEi");
};
#define CPA(D, S) \
    do { \
        AQ *_d = (D); \
        AQ *_s = (S); \
        _d->base = _s->base; \
        _d->base.d[11] = 0; \
        _d->f44 = _s->f44; \
        _d->f48 = _s->f48; \
        _d->f4c = _s->f4c; \
        _d->f50 = _s->f50; \
        _d->f54 = _s->f54; \
        _d->f58 = _s->f58; \
        _d->f5c = _s->f5c; \
        _d->f60 = _s->f60; \
        _d->f64 = _s->f64; \
        _d->blk68 = _s->blk68; \
        _d->fc0 = _s->fc0; \
        for (int _i = 0; _i < 15; _i++) \
            _d->slots[_i] = _s->slots[_i]; \
        _d->f538 = _s->f538; \
        _d->f53c = _s->f53c; \
        _d->f540 = _s->f540; \
        _d->f544 = _s->f544; \
        _d->f548 = _s->f548; \
        _d->f54c = _s->f54c; \
        _d->f550 = _s->f550; \
        _d->f554 = _s->f554; \
        _d->f558 = _s->f558; \
        _d->blk55c = _s->blk55c; \
        _d->blk568 = _s->blk568; \
        _d->f58c = _s->f58c; \
        _d->f590 = _s->f590; \
        _d->f594 = _s->f594; \
        _d->f598 = _s->f598; \
        _d->f59c = _s->f59c; \
        _d->f5a0 = _s->f5a0; \
        _d->f5a4 = _s->f5a4; \
        _d->f5a8 = _s->f5a8; \
        _d->f5ac = _s->f5ac; \
        _d->f5b0 = _s->f5b0; \
        _d->f5b4 = _s->f5b4; \
        _d->f5b8 = _s->f5b8; \
        _d->f5bc = _s->f5bc; \
        _d->f5c0 = _s->f5c0; \
        _d->f5c4 = _s->f5c4; \
        _d->f5c8 = _s->f5c8; \
        _d->f5cc = _s->f5cc; \
        _d->f5d0 = _s->f5d0; \
        _d->f5d4 = _s->f5d4; \
        _d->f5d8 = _s->f5d8; \
    } while (0)
struct BQ : Entity {
    char p4c[0x68 - 0x4c];
    int f68;
    char p6c[0x344 - 0x6c];
    char lom_gap_0[632]; int f344;
};
struct TSQ {
    char p0[0x30];
    char lom_gap_0[48]; unsigned flags;
    char lom_gap_1[4]; char p34[0x4e - 0x34];
    char lom_gap_2[24]; short cnt;
    SpEl *els;
    char p54[4];
    ArmyC *f58;
    int f5c;
    int f50cbc0() __asm__("__ZN7T50cbc014tsprite_50cbc0Ev");
    int f50c7f0() __asm__("__ZN1T17tsprite_all_readyEv");
};
struct ETQ {
    int f4f7120(void *, int, int) __asm__("__ZN7TableB96load_aEPvii");
    void f4fc2a0() __asm__("__ZN4E3Cb21cmb_step_moves_4fc2a0Ev");
};
struct TLQ {
    int *champion_brain_list_find(int) __asm__("__ZN8G1CListC24champion_brain_list_findEi");
    void tick_alarm_list_run(GameScript *, int, int) __asm__("__ZN8G1BListA19tick_alarm_list_runEPvjj");
};
struct MPQ {
    void f4a7d50(AQ *, int) __asm__("__ZN3Map13insert_entityEP6Entityi");
    void f4a6dd0(AQ *, int, int) __asm__("__ZN3Map11move_entityEP6Entityii");
};
struct CQ {
    void f4553d0() __asm__("__ZN6G2rIds19ent_refresh8_4553d0Ev");
};
struct DQ {
    void f42f630(int, int, int, int *, AQ *, int) __asm__("__ZN11G1DArmyPair7f42f630EiiiPiP5ArmyCi");
};
struct PLQ {
    void f4bbb70(int *, int *) __asm__("__ZN10E2Tn4bbb7023player_find_leader_slotEPiS0_");
#ifdef __LP64__
    void f4c1060(int *) __asm__("__ZN4G8Tn7f4c1060EPi");
#define LOM_45D_DELTA(x) ((int *)(x))
#else
    void f4c1060(int);
#define LOM_45D_DELTA(x) (x)
#endif
};
struct RecM {
    char p[0x400];
    void f52bb10(int, int) __asm__("__ZN4D2Bw7bt_swapEii");
};
struct XQ {
    char *f4b9570(int, int) __asm__("__lom_abi_18f62d0dd8");
};
struct XS {
    char *f4b9570(int, short) __asm__("__lom_abi_18f62d0dd8");
};
struct O9 {
    void f4ba870() __asm__("__ZN4G8Ev7f4ba870Ev");
};
extern char message_format_buffer[];
extern unsigned finish_combat_proc;
extern int g_5a7d68;
extern unsigned g_5a7c4c;
extern int g_5a7c50;
extern unsigned g_5a7c44;
extern int g_5a7c48;
extern unsigned terrain_sprite_owner_change_proc;
extern int g_5d2d44;
extern int app_quit_flag;
extern O9 g_5a9ddc;
extern XQ g_5cd358;
extern char str_fopen_rb[];
extern char g_5576f8[];
void *f539610(const char *, const char *);
void f53a790(const char *);
extern int __cdecl f53a090(char *buf, const char *fmt, ...);
struct GsF : GameState {
    int combat_setup_battle(int idA, int idB, void *flag, int u4, int u5, short *p6, short *p7, lom_iptr p8, lom_iptr p9);
    void f416400(int) __asm__("__ZN4Self14army_tu_416400Ei");
    void f45d090(AQ *) __asm__("__ZN6G3EMgr15rec_copy_45d090EP6G3ERec");
    void f50ba00() __asm__("__ZN4E4Tn18turn_events_50ba00Ev");
    void f45cea0(BQ *, AQ *, int) __asm__("__lom_abi_26f332f4dd");
};
#define S0 ((AQ *)((char *)this + 0x660))
#define S1 ((AQ *)((char *)this + 0xc3c))
#define S2 ((AQ *)((char *)this + 0x1218))
#define S3 ((AQ *)((char *)this + 0x17f4))
#define S4 ((AQ *)((char *)this + 0x1dd0))
#define S5 ((AQ *)((char *)this + 0x23ac))
#define S6 ((AQ *)((char *)this + 0x2988))
#define S7 ((AQ *)((char *)this + 0x2f64))
#define LOC(a) ((a)->base.d[7])
#define ID(a) ((a)->base.d[10])
#define FL(a) ((a)->base.d[12])
#define EXEC(t, p) ((VmQ *)g_vm_5a7b78)->f4d05e0((t), LOM_SVSTORED(p))
#define PUSH1(v) \
    do { \
        GameScript *_vm = g_vm_5a7b78; \
        VM_PUSH_FIELDS(_vm, 1, (v)); \
    } while (0)
#define PLAYER(o) (((o) < 0 || (o) > 15) ? (char *)0 : (char *)this + (o) * 0x1d84 + 0x5068)
int GsF::combat_setup_battle(int idA, int idB, void *flag, int u4, int u5, short *p6, short *p7, lom_iptr p8, lom_iptr p9)
{LOM_UNSHIFTED("src/eng/45d2e0_combat_setup_battle.cpp: view parted base: T:BQ@src/eng/45d2e0_combat_setup_battle.cpp + 0x0 as T:Entity@src/eng/45d2e0_combat_setup_battle.cpp"); LOM_UNSHIFTED("src/eng/45d2e0_combat_setup_battle.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as T:BQ@src/eng/45d2e0_combat_setup_battle.cpp"); LOM_UNSHIFTED("src/eng/45d2e0_combat_setup_battle.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as V:__ZN3GsF19combat_setup_battleEiiPviiPsS1_ll:tsp~159:54243@src/eng/45d2e0_combat_setup_battle.cpp"); LOM_UNSHIFTED("src/eng/45d2e0_combat_setup_battle.cpp: view parted flow: V:__ZN3GsF19combat_setup_battleEiiPviiPsS1_ll:k2~158:54272@src/eng/45d2e0_combat_setup_battle.cpp + 0x0 as A:__ZN4Self16bldg_link_43d490EP6Entity:t"); LOM_UNSHIFTED("src/eng/45d2e0_combat_setup_battle.cpp: view parted flow: V:__ZN3GsF19combat_setup_battleEiiPviiPsS1_ll:tsp~159:54243@src/eng/45d2e0_combat_setup_battle.cpp + 0x0 as A:__ZN4Self16bldg_link_43d490EP6Entity:t"); LOM_UNSHIFTED("src/eng/45d2e0_combat_setup_battle.cpp: view parted type: V:__ZN3GsF19combat_setup_battleEiiPviiPsS1_ll:t2:95425@src/eng/45d2e0_combat_setup_battle.cpp + 0x0 as T:TSQ@src/eng/45d2e0_combat_setup_battle.cpp");
    AQ *ea, *eb, *fb, *p1, *lk, *h, *m, *obj;
    TSQ *tsp;
    BQ *k3;
    Entity *k2;
    int locA, locB, ownA, ownB, sel, hid, h2, n, i, ret = 0, tot, r;
    bool bad;
    ea = (AQ *)find(idA, 0);
    eb = (AQ *)lookup_army(idB, flag ? 0x2f : 0xf);
    if (eb == 0)
        fb = (AQ *)find(idB, 1);
    if (ea == 0) {
        locA = 0;
        ownA = -1;
    } else {
        locA = (lom_cld(8, &((ea)->base.d[(14)])));
        ownA = lom_cld(8, &(ea->f48));
    }
    if (eb == 0) {
        if (fb == 0) {
            locB = 0;
            ownB = -1;
        } else {
            locB = (lom_cld(8, &((fb)->base.d[(14)])));
            ownB = fb->f5c;
        }
    } else {
        locB = (lom_cld(8, &((eb)->base.d[(14)])));
        ownB = lom_cld(8, &(eb->f48));
    }
    g_583100 = 0;
    if (flag == 0)
        ((CQ *)((char *)this + (29416)))->f4553d0();
    hid = EF(int, 4944);
    h2 = EF(int, 7360);
    ((AQ *)((char *)this + (2568)))->f4117f0(0);
    ((AQ *)((char *)this + (4984)))->f4117f0(0);
    ((AQ *)((char *)this + (12232)))->f4117f0(0);
    ((AQ *)((char *)this + (14648)))->f4117f0(0);
    ((AQ *)((char *)this + (17064)))->f4117f0(0);
    ((AQ *)((char *)this + (19480)))->f4117f0(0);
    ((AQ *)((char *)this + (7400)))->f411760();
    ((AQ *)((char *)this + (9816)))->f411760();
    lom_cst(8, &(((AQ *)((char *)this + (2568)))->f48),  (lom_cld(8, &(ea->f48))));
    lom_cst(8, &(((AQ *)((char *)this + (12232)))->f48),  (lom_cld(8, &(ea->f48))));
    lom_cst(8, &(((AQ *)((char *)this + (17064)))->f48),  (lom_cld(8, &(ea->f48))));
    lom_cst(8, &(((AQ *)((char *)this + (7400)))->f48),  (lom_cld(8, &(ea->f48))));
    lom_cst(8, &(((AQ *)((char *)this + (4984)))->f48),  (eb == 0 ? 0xf : eb->f48));
    lom_cst(8, &(((AQ *)((char *)this + (14648)))->f48),  (eb == 0 ? 0xf : eb->f48));
    lom_cst(8, &(((AQ *)((char *)this + (19480)))->f48),  (eb == 0 ? 0xf : eb->f48));
    lom_cst(8, &(((AQ *)((char *)this + (9816)))->f48),  (eb == 0 ? 0xf : eb->f48));
    lom_cst(8, &(((((AQ *)((char *)this + (2568))))->base.d[(14)])),  ((lom_cld(8, &((ea)->base.d[(14)])))));
    lom_cst(8, &(((((AQ *)((char *)this + (12232))))->base.d[(14)])),  ((lom_cld(8, &((ea)->base.d[(14)])))));
    lom_cst(8, &(((((AQ *)((char *)this + (17064))))->base.d[(14)])),  ((lom_cld(8, &((ea)->base.d[(14)])))));
    lom_cst(8, &(((((AQ *)((char *)this + (7400))))->base.d[(14)])),  ((lom_cld(8, &((ea)->base.d[(14)])))));
    lom_cst(8, &(((((AQ *)((char *)this + (4984))))->base.d[(14)])),  (eb == 0 ? ((fb)->base.d[(14)]) : ((eb)->base.d[(14)])));
    lom_cst(8, &(((((AQ *)((char *)this + (14648))))->base.d[(14)])),  (eb == 0 ? ((fb)->base.d[(14)]) : ((eb)->base.d[(14)])));
    lom_cst(8, &(((((AQ *)((char *)this + (19480))))->base.d[(14)])),  (eb == 0 ? ((fb)->base.d[(14)]) : ((eb)->base.d[(14)])));
    lom_cst(8, &(((((AQ *)((char *)this + (9816))))->base.d[(14)])),  (eb == 0 ? ((fb)->base.d[(14)]) : ((eb)->base.d[(14)])));
    sel = -1;
    lom_cst(8, &(((((AQ *)((char *)this + (2568))))->base.d[(20)])),  (-1));
    lom_cst(8, &(((((AQ *)((char *)this + (12232))))->base.d[(20)])),  (-1));
    lom_cst(8, &(((((AQ *)((char *)this + (17064))))->base.d[(20)])),  (-1));
    lom_cst(8, &(((((AQ *)((char *)this + (7400))))->base.d[(20)])),  (-6));
    lom_cst(8, &(((((AQ *)((char *)this + (4984))))->base.d[(20)])),  (-1));
    lom_cst(8, &(((((AQ *)((char *)this + (14648))))->base.d[(20)])),  (-1));
    lom_cst(8, &(((((AQ *)((char *)this + (19480))))->base.d[(20)])),  (-1));
    lom_cst(8, &(((((AQ *)((char *)this + (9816))))->base.d[(20)])),  (-7));
    if (ea->f48 == g_5a7d90[local_player_record_index].f0 && (((ea)->base.d[(24)]) & 0x20) != 0)
        sel = (lom_cld(8, &((ea)->base.d[(20)])));
    else if (eb != 0 && eb->f48 == g_5a7d90[local_player_record_index].f0 && (((eb)->base.d[(24)]) & 0x20) != 0)
        sel = (lom_cld(8, &((eb)->base.d[(20)])));
    if (flag != 0) {
        ea->f4117f0(2);
        lom_cst(8, &(((ea)->base.d[(20)])),  (idA));
        if (eb != 0) {
            eb->f4117f0(2);
            lom_cst(8, &(((eb)->base.d[(20)])),  (idB));
        }
    }
    f416400(idA);
    if (eb != 0 && (((eb)->base.d[(24)]) & 0x1c00000) == 0)
        f416400(idB);
    tsp = (TSQ *)find(idB, 1);
    if (tsp != 0)
        tsp->f50cbc0();
    k2 = find(idB, 2);
    if (k2 != 0 && PF(k2, Entity *, 144) != 0) {
        lom_delete(PF(k2, Entity *, 144));
        PF(k2, Entity *, 144) = 0;
    }
    k3 = (BQ *)find(idB, 3);
    if (k3 != 0) {
        k3->f344 = ( lom_cld ( 8 , & EF(int, 29528 ) ));
        if (k3->city_army != 0)
            lom_delete(PF(k3, Entity *, 136));
        k3->city_army = 0;
    }
    lom_cst(8, &((*(int *)((char *)this + (24312)))),  (-1));
    lom_cst(8, &((*(int *)((char *)this + (24320)))),  (-1));
    if (flag == 0) {
        char *name = g_5cd358.f4b9570(0x53, -1);
        void *fp = f539610(name, str_fopen_rb);
        if (fp == 0) {
            g_584ae8.f5047d0(g_5576f8);
            return 0;
        }
        ret = ((ETQ *)((char *)this + (29656)))->f4f7120(fp, 1, 1);
        eng_free(fp);
    } else {
        int *q = &EF(int, 167916);
        for (n = 15; n != 0; n--) {
            q[-0x2d] = -1;
            *q = -1;
            q[-0x2e] = -1;
            q[-1] = -1;
            q[-0x2f] = -1;
            q[-2] = -1;
            q += 3;
        }
        DQ *dq = (DQ *)((char *)this + (24328));
        int *arrA = &EF(int, 167728);
        int *arrB = &EF(int, 167908);
        dq->f42f630(locA, 0, 4, arrA, 0, idA);
        dq->f42f630(locB, 1, 4, arrB, 0, idB);
        dq->f42f630(locA, 0, 2, arrA, ((AQ *)((char *)this + (12232))), idA);
        dq->f42f630(locB, 1, 2, arrB, ((AQ *)((char *)this + (14648))), idB);
        dq->f42f630(locA, 0, 3, arrA, ((AQ *)((char *)this + (17064))), idA);
        dq->f42f630(locB, 1, 3, arrB, ((AQ *)((char *)this + (19480))), idB);
        dq->f42f630(locA, 0, 1, arrA, ((AQ *)((char *)this + (7400))), idA);
        dq->f42f630(locB, 1, 1, arrB, ((AQ *)((char *)this + (9816))), idB);
    }
    lom_cst(8, &(((AQ *)((char *)this + (7400)))->base.d[(20)]),  (-6));
    lom_cst(8, &(((AQ *)((char *)this + (9816)))->base.d[(20)]),  (-7));
    p1 = (AQ *)lookup_army(EF(int, 24312), 0x2f);
    if (p1 == 0) {
        if (hid != -1 && (h = (AQ *)find(hid, 0)) != 0) {
            h->army_restore_from_prisoner();
            EF(int, 4944) = -1;
        }
        if (0 < ((AQ *)((char *)this + (19480)))->unit_count)
            ((AQ *)((char *)this + (19480)))->army_restore_from_prisoner();
    } else if (p1->f48 == ownA) {
        do { AQ *_d = (((AQ *)((char *)this + (2568)))); AQ *_s = (p1); _d->base = _s->base; lom_cst(8, &(_d->base.d[(22)]),  (0)); lom_cst(8, &(_d->f44),  (lom_cld(8, &(_s->f44)))); lom_cst(8, &(_d->f48),  (lom_cld(8, &(_s->f48)))); lom_cst(8, &(_d->unit_count),  (lom_cld(8, &(_s->unit_count)))); lom_cst(8, &(_d->f50),  (lom_cld(8, &(_s->f50)))); lom_cst(8, &(_d->f54),  (lom_cld(8, &(_s->f54)))); lom_cst(8, &(_d->f58),  (lom_cld(8, &(_s->f58)))); _d->f5c = _s->f5c; _d->f60 = _s->f60; _d->f64 = _s->f64; _d->blk68 = _s->blk68; _d->fc0 = _s->fc0; for (int _i = 0; _i < 15; _i++) _d->slots[_i] = _s->slots[_i]; lom_cst(8, &(_d->f538),  (lom_cld(8, &(_s->f538)))); _d->f53c = _s->f53c; _d->f540 = _s->f540; _d->f544 = _s->f544; _d->f548 = _s->f548; _d->f54c = _s->f54c; _d->f550 = _s->f550; _d->f554 = _s->f554; _d->f558 = _s->f558; _d->blk55c = _s->blk55c; _d->blk568 = _s->blk568; lom_cst(8, &(_d->f58c),  (lom_cld(8, &(_s->f58c)))); _d->f590 = _s->f590; _d->f594 = _s->f594; lom_cst(8, &(_d->f598),  (lom_cld(8, &(_s->f598)))); _d->f59c = _s->f59c; _d->f5a0 = _s->f5a0; _d->f5a4 = _s->f5a4; _d->f5a8 = _s->f5a8; _d->f5ac = _s->f5ac; lom_cst(8, &(_d->f5b0),  (lom_cld(8, &(_s->f5b0)))); _d->f5b4 = _s->f5b4; _d->f5b8 = _s->f5b8; _d->f5bc = _s->f5bc; _d->f5c0 = _s->f5c0; _d->f5c4 = _s->f5c4; _d->f5c8 = _s->f5c8; _d->f5cc = _s->f5cc; _d->f5d0 = _s->f5d0; _d->f5d4 = _s->f5d4; _d->f5d8 = _s->f5d8; } while (0);
        if (hid != -1 && (h = (AQ *)find(hid, 0)) != 0) {
            lom_cst(8, &(h->f5b0),  ((lom_cld(8, &((((AQ *)((char *)this + (2568))))->base.d[(20)])))));
            h->f410af0(-1);
            p1->army_set_held_prisoner(h);
            p1->f420630();
        }
        if (0 < ((AQ *)((char *)this + (19480)))->unit_count) {
            if (hid == -1) {
                m = (AQ *)find(((((AQ *)((char *)this + (19480))))->base.d[(20)]), 0);
            L45db70:
                if ((((m)->base.d[(24)]) & 0x1c00000) != 0)
                    m->army_exit_site();
                m->army_make_prisoner_of(p1);
                ((Entity *)m)->vslot11();
                m->f420630();
                lom_cst(8, &(((m)->base.d[(24)])),  (((m)->base.d[(24)]) & 0xfffff7ff));
                m->f410af0(-1);
                p1->army_set_held_prisoner(m);
                p1->f420630();
            } else {
                m = (AQ *)find(((((AQ *)((char *)this + (19480))))->base.d[(20)]), 0);
                h = (AQ *)find(hid, 0);
                bad = false;
                if (h != 0 && m != 0) {
                    if (h->f5b8 != m->f48 || 3 < m->unit_count + h->unit_count)
                        bad = true;
                    if (bad) {
                        h->army_restore_from_prisoner();
                        goto L45db70;
                    }
                    m->f4c23b0(h);
                    lom_cst(8, &(((m)->base.d[(24)])),  (((m)->base.d[(24)]) & 0xfffff7ff));
                    ((Entity *)m)->vslot11();
                    m->f420630();
                    m->f410af0(-1);
                    m->army_restore_from_prisoner();
                    h->f4117f0(0);
                    ((AQ *)((char *)this + (19480)))->f4117f0(0);
                    f416400(((h)->base.d[(20)]));
                    m->army_make_prisoner_of(p1);
                    p1->army_set_held_prisoner(m);
                    p1->f420630();
                }
            }
        }
    } else if (hid != -1 && (h = (AQ *)find(hid, 0)) != 0) {
        h->army_restore_from_prisoner();
        EF(int, 4944) = -1;
    }
    lk = (AQ *)lookup_army(EF(int, 24320), 0x2f);
    if (lk != 0) {
        if (LOM_LINKIDX(((Entity *)lk)->get_link()) != ownB) {
            lom_cst(8, &((*(int *)((char *)this + (24320)))),  (-1));
            lk = 0;
        }
    }
    if (lk == 0) {
        if (h2 != -1 && (h = (AQ *)find(h2, 0)) != 0) {
            h->army_restore_from_prisoner();
            EF(int, 7360) = -1;
        }
    } else {
        do { AQ *_d = (((AQ *)((char *)this + (4984)))); AQ *_s = (lk); _d->base = _s->base; lom_cst(8, &(_d->base.d[(22)]),  (0)); lom_cst(8, &(_d->f44),  (lom_cld(8, &(_s->f44)))); lom_cst(8, &(_d->f48),  (lom_cld(8, &(_s->f48)))); lom_cst(8, &(_d->unit_count),  (lom_cld(8, &(_s->unit_count)))); lom_cst(8, &(_d->f50),  (lom_cld(8, &(_s->f50)))); lom_cst(8, &(_d->f54),  (lom_cld(8, &(_s->f54)))); lom_cst(8, &(_d->f58),  (lom_cld(8, &(_s->f58)))); _d->f5c = _s->f5c; _d->f60 = _s->f60; _d->f64 = _s->f64; _d->blk68 = _s->blk68; _d->fc0 = _s->fc0; for (int _i = 0; _i < 15; _i++) _d->slots[_i] = _s->slots[_i]; lom_cst(8, &(_d->f538),  (lom_cld(8, &(_s->f538)))); _d->f53c = _s->f53c; _d->f540 = _s->f540; _d->f544 = _s->f544; _d->f548 = _s->f548; _d->f54c = _s->f54c; _d->f550 = _s->f550; _d->f554 = _s->f554; _d->f558 = _s->f558; _d->blk55c = _s->blk55c; _d->blk568 = _s->blk568; lom_cst(8, &(_d->f58c),  (lom_cld(8, &(_s->f58c)))); _d->f590 = _s->f590; _d->f594 = _s->f594; lom_cst(8, &(_d->f598),  (lom_cld(8, &(_s->f598)))); _d->f59c = _s->f59c; _d->f5a0 = _s->f5a0; _d->f5a4 = _s->f5a4; _d->f5a8 = _s->f5a8; _d->f5ac = _s->f5ac; lom_cst(8, &(_d->f5b0),  (lom_cld(8, &(_s->f5b0)))); _d->f5b4 = _s->f5b4; _d->f5b8 = _s->f5b8; _d->f5bc = _s->f5bc; _d->f5c0 = _s->f5c0; _d->f5c4 = _s->f5c4; _d->f5c8 = _s->f5c8; _d->f5cc = _s->f5cc; _d->f5d0 = _s->f5d0; _d->f5d4 = _s->f5d4; _d->f5d8 = _s->f5d8; } while (0);
        if (h2 != -1 && (h = (AQ *)find(h2, 0)) != 0) {
            lom_cst(8, &(h->f5b0),  ((lom_cld(8, &((((AQ *)((char *)this + (4984))))->base.d[(20)])))));
            h->f410af0(-1);
            lk->army_set_held_prisoner(h);
            lk->f420630();
        }
        if (0 < ((AQ *)((char *)this + (17064)))->unit_count) {
            if (h2 == -1) {
                m = (AQ *)find(((((AQ *)((char *)this + (17064))))->base.d[(20)]), 0);
                if ((((m)->base.d[(24)]) & 0x1c00000) != 0)
                    m->army_exit_site();
                ((Entity *)m)->vslot11();
                m->f420630();
                lom_cst(8, &(((m)->base.d[(24)])),  (((m)->base.d[(24)]) & 0xfffff7ff));
                m->army_make_prisoner_of(lk);
            L45e026:
                m->f410af0(-1);
                lk->army_set_held_prisoner(m);
                lk->f420630();
            } else {
                m = (AQ *)find(((((AQ *)((char *)this + (17064))))->base.d[(20)]), 0);
                h = (AQ *)find(h2, 0);
                bad = false;
                if (h != 0 && m != 0) {
                    if (h->f5b8 != m->f48 || 3 < m->unit_count + h->unit_count)
                        bad = true;
                    if (bad) {
                        h->army_restore_from_prisoner();
                        if ((((m)->base.d[(24)]) & 0x1c00000) != 0)
                            m->army_exit_site();
                        m->army_make_prisoner_of(lk);
                        ((Entity *)m)->vslot11();
                        m->f420630();
                        lom_cst(8, &(((m)->base.d[(24)])),  (((m)->base.d[(24)]) & 0xfffff7ff));
                        goto L45e026;
                    }
                    m->f4c23b0(h);
                    lom_cst(8, &(((m)->base.d[(24)])),  (((m)->base.d[(24)]) & 0xfffff7ff));
                    ((Entity *)m)->vslot11();
                    m->f420630();
                    m->f410af0(-1);
                    m->army_restore_from_prisoner();
                    h->f4117f0(0);
                    ((AQ *)((char *)this + (17064)))->f4117f0(0);
                    f416400(((h)->base.d[(20)]));
                    m->army_make_prisoner_of(lk);
                    lk->army_set_held_prisoner(m);
                    lk->f420630();
                }
            }
        }
    }
    if (k3 != 0 && LOM_LINKIDX(((Entity *)k3)->get_link()) == ownB) {
        obj = PF(k3, AQ *, 136);
        if (obj == 0) {
            if (p1 != 0) {
                f45cea0(k3, p1, 1);
                p1 = PF(k3, AQ *, 136);
                do { AQ *_d = (((AQ *)((char *)this + (2568)))); AQ *_s = (p1); _d->base = _s->base; lom_cst(8, &(_d->base.d[(22)]),  (0)); lom_cst(8, &(_d->f44),  (lom_cld(8, &(_s->f44)))); lom_cst(8, &(_d->f48),  (lom_cld(8, &(_s->f48)))); lom_cst(8, &(_d->unit_count),  (lom_cld(8, &(_s->unit_count)))); lom_cst(8, &(_d->f50),  (lom_cld(8, &(_s->f50)))); lom_cst(8, &(_d->f54),  (lom_cld(8, &(_s->f54)))); lom_cst(8, &(_d->f58),  (lom_cld(8, &(_s->f58)))); _d->f5c = _s->f5c; _d->f60 = _s->f60; _d->f64 = _s->f64; _d->blk68 = _s->blk68; _d->fc0 = _s->fc0; for (int _i = 0; _i < 15; _i++) _d->slots[_i] = _s->slots[_i]; lom_cst(8, &(_d->f538),  (lom_cld(8, &(_s->f538)))); _d->f53c = _s->f53c; _d->f540 = _s->f540; _d->f544 = _s->f544; _d->f548 = _s->f548; _d->f54c = _s->f54c; _d->f550 = _s->f550; _d->f554 = _s->f554; _d->f558 = _s->f558; _d->blk55c = _s->blk55c; _d->blk568 = _s->blk568; lom_cst(8, &(_d->f58c),  (lom_cld(8, &(_s->f58c)))); _d->f590 = _s->f590; _d->f594 = _s->f594; lom_cst(8, &(_d->f598),  (lom_cld(8, &(_s->f598)))); _d->f59c = _s->f59c; _d->f5a0 = _s->f5a0; _d->f5a4 = _s->f5a4; _d->f5a8 = _s->f5a8; _d->f5ac = _s->f5ac; lom_cst(8, &(_d->f5b0),  (lom_cld(8, &(_s->f5b0)))); _d->f5b4 = _s->f5b4; _d->f5b8 = _s->f5b8; _d->f5bc = _s->f5bc; _d->f5c0 = _s->f5c0; _d->f5c4 = _s->f5c4; _d->f5c8 = _s->f5c8; _d->f5cc = _s->f5cc; _d->f5d0 = _s->f5d0; _d->f5d4 = _s->f5d4; _d->f5d8 = _s->f5d8; } while (0);
                lom_cst(8, &((*(int *)((char *)this + (24312)))),  ((lom_cld(8, &((p1)->base.d[(20)])))));
                lom_cst(8, &((*(int *)((char *)this + (24320)))),  (-1));
            }
        } else if ((((obj)->base.d[(24)]) & 0x400) == 0) {
            do { AQ *_d = (((AQ *)((char *)this + (4984)))); AQ *_s = (obj); _d->base = _s->base; lom_cst(8, &(_d->base.d[(22)]),  (0)); lom_cst(8, &(_d->f44),  (lom_cld(8, &(_s->f44)))); lom_cst(8, &(_d->f48),  (lom_cld(8, &(_s->f48)))); lom_cst(8, &(_d->unit_count),  (lom_cld(8, &(_s->unit_count)))); lom_cst(8, &(_d->f50),  (lom_cld(8, &(_s->f50)))); lom_cst(8, &(_d->f54),  (lom_cld(8, &(_s->f54)))); lom_cst(8, &(_d->f58),  (lom_cld(8, &(_s->f58)))); _d->f5c = _s->f5c; _d->f60 = _s->f60; _d->f64 = _s->f64; _d->blk68 = _s->blk68; _d->fc0 = _s->fc0; for (int _i = 0; _i < 15; _i++) _d->slots[_i] = _s->slots[_i]; lom_cst(8, &(_d->f538),  (lom_cld(8, &(_s->f538)))); _d->f53c = _s->f53c; _d->f540 = _s->f540; _d->f544 = _s->f544; _d->f548 = _s->f548; _d->f54c = _s->f54c; _d->f550 = _s->f550; _d->f554 = _s->f554; _d->f558 = _s->f558; _d->blk55c = _s->blk55c; _d->blk568 = _s->blk568; lom_cst(8, &(_d->f58c),  (lom_cld(8, &(_s->f58c)))); _d->f590 = _s->f590; _d->f594 = _s->f594; lom_cst(8, &(_d->f598),  (lom_cld(8, &(_s->f598)))); _d->f59c = _s->f59c; _d->f5a0 = _s->f5a0; _d->f5a4 = _s->f5a4; _d->f5a8 = _s->f5a8; _d->f5ac = _s->f5ac; lom_cst(8, &(_d->f5b0),  (lom_cld(8, &(_s->f5b0)))); _d->f5b4 = _s->f5b4; _d->f5b8 = _s->f5b8; _d->f5bc = _s->f5bc; _d->f5c0 = _s->f5c0; _d->f5c4 = _s->f5c4; _d->f5c8 = _s->f5c8; _d->f5cc = _s->f5cc; _d->f5d0 = _s->f5d0; _d->f5d4 = _s->f5d4; _d->f5d8 = _s->f5d8; } while (0);
        } else if (lk == 0 || (((lk)->base.d[(24)]) & 0x400) != 0) {
            lom_cst(8, &(((obj)->base.d[(24)])),  (((obj)->base.d[(24)]) & 0xffbfffff));
#ifdef __LP64__
            m = PF(k3, AQ *, 136);
            ((MPQ *)((char *)this + (29616)))->f4a7d50(m, ((m)->base.d[(14)]));
#else
            ((MPQ *)((char *)this + 0x482c))->f4a7d50(PF(k3, AQ *, 0x44), LOC(PF(k3, AQ *, 0x44)));
#endif
            m = PF(k3, AQ *, 136);
            r = m->f413180(((m)->base.d[(14)]));
            ((MPQ *)((char *)this + (29616)))->f4a6dd0(m, ((m)->base.d[(14)]), r);
            obj = PF(k3, AQ *, 136);
            do { AQ *_d = (((AQ *)((char *)this + (14648)))); AQ *_s = (obj); _d->base = _s->base; lom_cst(8, &(_d->base.d[(22)]),  (0)); lom_cst(8, &(_d->f44),  (lom_cld(8, &(_s->f44)))); lom_cst(8, &(_d->f48),  (lom_cld(8, &(_s->f48)))); lom_cst(8, &(_d->unit_count),  (lom_cld(8, &(_s->unit_count)))); lom_cst(8, &(_d->f50),  (lom_cld(8, &(_s->f50)))); lom_cst(8, &(_d->f54),  (lom_cld(8, &(_s->f54)))); lom_cst(8, &(_d->f58),  (lom_cld(8, &(_s->f58)))); _d->f5c = _s->f5c; _d->f60 = _s->f60; _d->f64 = _s->f64; _d->blk68 = _s->blk68; _d->fc0 = _s->fc0; for (int _i = 0; _i < 15; _i++) _d->slots[_i] = _s->slots[_i]; lom_cst(8, &(_d->f538),  (lom_cld(8, &(_s->f538)))); _d->f53c = _s->f53c; _d->f540 = _s->f540; _d->f544 = _s->f544; _d->f548 = _s->f548; _d->f54c = _s->f54c; _d->f550 = _s->f550; _d->f554 = _s->f554; _d->f558 = _s->f558; _d->blk55c = _s->blk55c; _d->blk568 = _s->blk568; lom_cst(8, &(_d->f58c),  (lom_cld(8, &(_s->f58c)))); _d->f590 = _s->f590; _d->f594 = _s->f594; lom_cst(8, &(_d->f598),  (lom_cld(8, &(_s->f598)))); _d->f59c = _s->f59c; _d->f5a0 = _s->f5a0; _d->f5a4 = _s->f5a4; _d->f5a8 = _s->f5a8; _d->f5ac = _s->f5ac; lom_cst(8, &(_d->f5b0),  (lom_cld(8, &(_s->f5b0)))); _d->f5b4 = _s->f5b4; _d->f5b8 = _s->f5b8; _d->f5bc = _s->f5bc; _d->f5c0 = _s->f5c0; _d->f5c4 = _s->f5c4; _d->f5c8 = _s->f5c8; _d->f5cc = _s->f5cc; _d->f5d0 = _s->f5d0; _d->f5d4 = _s->f5d4; _d->f5d8 = _s->f5d8; } while (0);
            PF(k3, AQ *, 136) = 0;
            if (p1 == 0) {
                k3->f68 = -1;
            } else {
                f45cea0(k3, p1, 1);
                p1 = PF(k3, AQ *, 136);
                do { AQ *_d = (((AQ *)((char *)this + (2568)))); AQ *_s = (p1); _d->base = _s->base; lom_cst(8, &(_d->base.d[(22)]),  (0)); lom_cst(8, &(_d->f44),  (lom_cld(8, &(_s->f44)))); lom_cst(8, &(_d->f48),  (lom_cld(8, &(_s->f48)))); lom_cst(8, &(_d->unit_count),  (lom_cld(8, &(_s->unit_count)))); lom_cst(8, &(_d->f50),  (lom_cld(8, &(_s->f50)))); lom_cst(8, &(_d->f54),  (lom_cld(8, &(_s->f54)))); lom_cst(8, &(_d->f58),  (lom_cld(8, &(_s->f58)))); _d->f5c = _s->f5c; _d->f60 = _s->f60; _d->f64 = _s->f64; _d->blk68 = _s->blk68; _d->fc0 = _s->fc0; for (int _i = 0; _i < 15; _i++) _d->slots[_i] = _s->slots[_i]; lom_cst(8, &(_d->f538),  (lom_cld(8, &(_s->f538)))); _d->f53c = _s->f53c; _d->f540 = _s->f540; _d->f544 = _s->f544; _d->f548 = _s->f548; _d->f54c = _s->f54c; _d->f550 = _s->f550; _d->f554 = _s->f554; _d->f558 = _s->f558; _d->blk55c = _s->blk55c; _d->blk568 = _s->blk568; lom_cst(8, &(_d->f58c),  (lom_cld(8, &(_s->f58c)))); _d->f590 = _s->f590; _d->f594 = _s->f594; lom_cst(8, &(_d->f598),  (lom_cld(8, &(_s->f598)))); _d->f59c = _s->f59c; _d->f5a0 = _s->f5a0; _d->f5a4 = _s->f5a4; _d->f5a8 = _s->f5a8; _d->f5ac = _s->f5ac; lom_cst(8, &(_d->f5b0),  (lom_cld(8, &(_s->f5b0)))); _d->f5b4 = _s->f5b4; _d->f5b8 = _s->f5b8; _d->f5bc = _s->f5bc; _d->f5c0 = _s->f5c0; _d->f5c4 = _s->f5c4; _d->f5c8 = _s->f5c8; _d->f5cc = _s->f5cc; _d->f5d0 = _s->f5d0; _d->f5d4 = _s->f5d4; _d->f5d8 = _s->f5d8; } while (0);
            }
        }
    }
    obj = (AQ *)lookup_army(EF(int, 24312), 0x2f);
    if (obj == 0)
        obj = (AQ *)lookup_army(EF(int, 24320), 0x2f);
    if (flag != 0) {
        if (obj == 0) {
            EF(int, 167724) = -1;
        } else {
            (*(int *)((char *)this + (167724))) = (lom_cld(8, &((obj)->base.d[(20)])));
            ((AQ *)((char *)this + (7400)))->f415b10(obj, (unsigned)(obj->f48 != ((AQ *)((char *)this + (7400)))->f48));
            ((AQ *)((char *)this + (9816)))->f415b10(obj, (unsigned)(obj->f48 != ((AQ *)((char *)this + (9816)))->f48));
            m = ((AQ *)((char *)this + (17064)));
            if ((*(int *)((char *)this + (167724))) != ((((AQ *)((char *)this + (2568))))->base.d[(20)]))
                m = ((AQ *)((char *)this + (19480)));
            m->f415b10(obj, 1);
        }
    }
    if (obj == 0) {
        EF(int, 167724) = -1;
    } else {
        (*(int *)((char *)this + (167724))) = (lom_cld(8, &((obj)->base.d[(20)])));
        obj->f415a60();
    }
    n = 0;
    if (0 < ((AQ *)((char *)this + (7400)))->unit_count) {
        do {
            UQ *u = &((AQ *)((char *)this + (7400)))->slots[n];
            if (u->unit_is_leader() != 0)
                EF(int, 29320) = 1;
            if (u->d[(8)] != 0) {
                int *t = ((TLQ *)((char *)this + (31448)))->champion_brain_list_find(u->d[(14)]);
                if (t != 0) {
                    i = 0;
                    int got = -1;
                    if (0 < ((AQ *)((char *)this + (4984)))->unit_count) {
                        do {
                            if (((AQ *)((char *)this + (4984)))->slots[i].f529140() != 0) {
                                got = lom_cld(8, &(((AQ *)((char *)this + (4984)))->slots[i].d[(14)]));
                                break;
                            }
                            i++;
                        } while (i < ((AQ *)((char *)this + (4984)))->unit_count);
                    }
                    t[3] = got;
                    t[2] = lom_cld(8, &(((AQ *)((char *)this + (4984)))->f48));
                }
            }
            n++;
        } while (n < ((AQ *)((char *)this + (7400)))->unit_count);
    }
    n = 0;
    if (0 < ((AQ *)((char *)this + (9816)))->unit_count) {
        do {
            UQ *u = &((AQ *)((char *)this + (9816)))->slots[n];
            if (u->unit_is_leader() != 0)
                EF(int, 29324) = 1;
            if (u->d[(8)] != 0) {
                int *t = ((TLQ *)((char *)this + (31448)))->champion_brain_list_find(u->d[(14)]);
                if (t != 0) {
                    i = 0;
                    int got = -1;
                    if (0 < ((AQ *)((char *)this + (2568)))->unit_count) {
                        do {
                            if (((AQ *)((char *)this + (2568)))->slots[i].f529140() != 0) {
                                got = lom_cld(8, &(((AQ *)((char *)this + (2568)))->slots[i].d[(14)]));
                                break;
                            }
                            i++;
                        } while (i < ((AQ *)((char *)this + (2568)))->unit_count);
                    }
                    t[3] = got;
                    t[2] = lom_cld(8, &(((AQ *)((char *)this + (2568)))->f48));
                }
            }
            n++;
        } while (n < ((AQ *)((char *)this + (9816)))->unit_count);
    }
    {
        char *pl = (((((AQ *)((char *)this + (2568)))->f48) < 0 || (((AQ *)((char *)this + (2568)))->f48) > 15) ? (char *)0 : (char *)this + ((lom_ix((((AQ *)((char *)this + (2568)))->f48) * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256));
        if (pl != 0)
            *(unsigned *)(pl + (5920)) |= 0x40;
        pl = (((((AQ *)((char *)this + (4984)))->f48) < 0 || (((AQ *)((char *)this + (4984)))->f48) > 15) ? (char *)0 : (char *)this + ((lom_ix((((AQ *)((char *)this + (4984)))->f48) * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256));
        if (pl != 0)
            *(unsigned *)(pl + (5920)) |= 0x40;
    }
    if (EF(int, 29320) == 0 && EF(int, 29328) != 0) {
        n = 0;
        EF(int, 29320) = 1;
        if (0 < ((AQ *)((char *)this + (2568)))->unit_count) {
            do {
                if (((AQ *)((char *)this + (2568)))->slots[n].unit_is_leader() != 0)
                    EF(int, 29320) = 0;
                n++;
            } while (n < ((AQ *)((char *)this + (2568)))->unit_count);
        }
        n = 0;
        if (0 < ((AQ *)((char *)this + (12232)))->unit_count) {
            do {
                if (((AQ *)((char *)this + (12232)))->slots[n].unit_is_leader() != 0)
                    EF(int, 29320) = 0;
                n++;
            } while (n < ((AQ *)((char *)this + (12232)))->unit_count);
        }
    }
    if (EF(int, 29324) == 0 && EF(int, 29332) != 0) {
        n = 0;
        EF(int, 29324) = 1;
        if (0 < ((AQ *)((char *)this + (4984)))->unit_count) {
            do {
                if (((AQ *)((char *)this + (4984)))->slots[n].unit_is_leader() != 0)
                    EF(int, 29324) = 0;
                n++;
            } while (n < ((AQ *)((char *)this + (4984)))->unit_count);
        }
        n = 0;
        if (0 < ((AQ *)((char *)this + (14648)))->unit_count) {
            do {
                if (((AQ *)((char *)this + (14648)))->slots[n].unit_is_leader() != 0)
                    EF(int, 29324) = 0;
                n++;
            } while (n < ((AQ *)((char *)this + (14648)))->unit_count);
        }
    }
    f50ba00();
    EXEC(finish_combat_proc, g_5a7d68);
    f45d090(((AQ *)((char *)this + (2568))));
    f45d090(((AQ *)((char *)this + (4984))));
    f45d090(((AQ *)((char *)this + (12232))));
    f45d090(((AQ *)((char *)this + (14648))));
    f45d090(((AQ *)((char *)this + (17064))));
    f45d090(((AQ *)((char *)this + (19480))));
    if (flag != 0) {
        if (-1 < ((((AQ *)((char *)this + (2568))))->base.d[(20)]) && (n = 0, 0 < ((AQ *)((char *)this + (2568)))->unit_count)) {
            do {
                ((AQ *)((char *)this + (2568)))->slots[n].f428720(((((AQ *)((char *)this + (2568))))->base.d[(20)]), n);
                n++;
            } while (n < ((AQ *)((char *)this + (2568)))->unit_count);
        }
        if (-1 < ((((AQ *)((char *)this + (4984))))->base.d[(20)]) && (n = 0, 0 < ((AQ *)((char *)this + (4984)))->unit_count)) {
            do {
                ((AQ *)((char *)this + (4984)))->slots[n].f428720(((((AQ *)((char *)this + (4984))))->base.d[(20)]), n);
                n++;
            } while (n < ((AQ *)((char *)this + (4984)))->unit_count);
        }
        if (-1 < ((((AQ *)((char *)this + (12232))))->base.d[(20)]) && (n = 0, 0 < ((AQ *)((char *)this + (12232)))->unit_count)) {
            do {
                ((AQ *)((char *)this + (12232)))->slots[n].f428720(((((AQ *)((char *)this + (12232))))->base.d[(20)]), n);
                n++;
            } while (n < ((AQ *)((char *)this + (12232)))->unit_count);
        }
        if (-1 < ((((AQ *)((char *)this + (14648))))->base.d[(20)]) && (n = 0, 0 < ((AQ *)((char *)this + (14648)))->unit_count)) {
            do {
                ((AQ *)((char *)this + (14648)))->slots[n].f428720(((((AQ *)((char *)this + (14648))))->base.d[(20)]), n);
                n++;
            } while (n < ((AQ *)((char *)this + (14648)))->unit_count);
        }
        if (-1 < ((((AQ *)((char *)this + (17064))))->base.d[(20)]) && (n = 0, 0 < ((AQ *)((char *)this + (17064)))->unit_count)) {
            do {
                ((AQ *)((char *)this + (17064)))->slots[n].f428720(((((AQ *)((char *)this + (17064))))->base.d[(20)]), n);
                n++;
            } while (n < ((AQ *)((char *)this + (17064)))->unit_count);
        }
        if (-1 < ((((AQ *)((char *)this + (19480))))->base.d[(20)]) && (n = 0, 0 < ((AQ *)((char *)this + (19480)))->unit_count)) {
            do {
                ((AQ *)((char *)this + (19480)))->slots[n].f428720(((((AQ *)((char *)this + (19480))))->base.d[(20)]), n);
                n++;
            } while (n < ((AQ *)((char *)this + (19480)))->unit_count);
        }
    }
    ((ETQ *)((char *)this + (29656)))->f4fc2a0();
    if (EF(int, 29320) == 0) {
        if (EF(int, 29324) != 0)
            goto L45f041;
    } else {
        do { GameScript *_vm = g_vm_5a7b78; LOM_PUSH_FIELDS(_vm, (1), (((AQ *)((char *)this + (2568)))->f48)); } while (0);
        EXEC(g_5a7c4c, g_5a7c50);
        if (app_quit_flag != 0)
            return 1;
    L45f041:
        if (EF(int, 29324) != 0) {
            do { GameScript *_vm = g_vm_5a7b78; LOM_PUSH_FIELDS(_vm, (1), (((AQ *)((char *)this + (4984)))->f48)); } while (0);
            EXEC(g_5a7c4c, g_5a7c50);
            if (app_quit_flag != 0)
                return 1;
        }
        if (EF(int, 29408) == 2) {
            EF(int, 29408) = 0;
            return 1;
        }
        if (EF(int, 29408) == 1)
            return 1;
    }
    bad = false;
    if (tsp != 0) {
        n = 0;
        short *sp = &EF(short, 168868);
        do {
            if (-1 < *sp && *sp != EF(short, 168888) && sp[-10] == 0) {
                bad = true;
                break;
            }
            n++;
            sp++;
        } while (n < 10);
    }
    tot = ((AQ *)((char *)this + (4984)))->unit_count + ((AQ *)((char *)this + (19480)))->unit_count + ((AQ *)((char *)this + (9816)))->unit_count + ((AQ *)((char *)this + (14648)))->unit_count;
    if (tsp != 0) {
        if (0 < tot) {
            EF(int, 168088) = 3;
            if (lk != 0 || p1 == 0 || bad) {
                if (tsp->f50c7f0() == 0) {
                    if (EF(int, 168936) == 0) {
                        if (p1 == 0 && lk == 0 && ((AQ *)((char *)this + (12232)))->unit_count == 0)
                            EXEC(EF(unsigned, 166688), EF(int, 166696));
                        else
                            EXEC(EF(unsigned, 166720), EF(int, 166728));
                    } else if (((AQ *)((char *)this + (2568)))->unit_count == 0 && ((AQ *)((char *)this + (4984)))->unit_count == 0) {
                        if (((AQ *)((char *)this + (12232)))->unit_count == 0)
                            EXEC(EF(unsigned, 166688), EF(int, 166696));
                        else
                            EXEC(EF(unsigned, 166720), EF(int, 166728));
                    } else if (((AQ *)((char *)this + (12232)))->unit_count == 0) {
                        if (((AQ *)((char *)this + (14648)))->unit_count == 0 || ((AQ *)((char *)this + (19480)))->unit_count != 0 || ((AQ *)((char *)this + (9816)))->unit_count != 0 || ((AQ *)((char *)this + (4984)))->unit_count != 0) {
                            if (((AQ *)((char *)this + (2568)))->unit_count == 0 || ((AQ *)((char *)this + (4984)))->unit_count != 0)
                                EXEC(EF(unsigned, 166656), EF(int, 166664));
                            else
                                EXEC(EF(unsigned, 166640), EF(int, 166648));
                        } else {
                            EXEC(EF(unsigned, 166704), EF(int, 166712));
                        }
                    } else {
                        EXEC(EF(unsigned, 166672), EF(int, 166680));
                    }
                }
            } else {
                if (tsp->f50c7f0() == 0) {
                    tsp->flags |= 4;
                    short *pp = &EF(short, 168848);
                    for (n = 10; n != 0; n--) {
                        if (-1 < pp[10])
                            *pp = 1;
                        pp++;
                    }
                    n = 0;
                    if (0 < tsp->cnt) {
                        do {
                            tsp->els[n].b = 1;
                            if (tsp->els[n].c != 0) {
                                lom_delete(tsp->els[n].c);
                                tsp->els[n].c = 0;
                            }
                            n++;
                        } while (n < tsp->cnt);
                    }
                    tsp->f5c = lom_cld(8, &(((AQ *)((char *)this + (2568)))->f48));
                    if (((AQ *)((char *)this + (14648)))->unit_count == 0 || ((AQ *)((char *)this + (19480)))->unit_count != 0 || ((AQ *)((char *)this + (9816)))->unit_count != 0 || ((AQ *)((char *)this + (4984)))->unit_count != 0)
                        EXEC(EF(unsigned, 166640), EF(int, 166648));
                    else
                        EXEC(EF(unsigned, 166704), EF(int, 166712));
                } else {
                    do { GameScript *_vm = g_vm_5a7b78; LOM_PUSH_FIELDS(_vm, (1), (((((AQ *)((char *)this + (2568))))->base.d[(20)]))); } while (0);
                    do { GameScript *_vm = g_vm_5a7b78; LOM_PUSH_FIELDS(_vm, (1), (idB)); } while (0);
                    EXEC(terrain_sprite_owner_change_proc, g_5d2d44);
                    tsp->f5c = lom_cld(8, &(((AQ *)((char *)this + (2568)))->f48));
                    f45d090(((AQ *)((char *)this + (2568))));
                }
                if ((((p1)->base.d[(24)]) & 0x1c00000) == 0) {
                    p1->f4225a0(tsp, 1);
                    p1 = (AQ *)tsp->f58;
                }
                do { AQ *_d = (((AQ *)((char *)this + (2568)))); AQ *_s = (p1); _d->base = _s->base; lom_cst(8, &(_d->base.d[(22)]),  (0)); lom_cst(8, &(_d->f44),  (lom_cld(8, &(_s->f44)))); lom_cst(8, &(_d->f48),  (lom_cld(8, &(_s->f48)))); lom_cst(8, &(_d->unit_count),  (lom_cld(8, &(_s->unit_count)))); lom_cst(8, &(_d->f50),  (lom_cld(8, &(_s->f50)))); lom_cst(8, &(_d->f54),  (lom_cld(8, &(_s->f54)))); lom_cst(8, &(_d->f58),  (lom_cld(8, &(_s->f58)))); _d->f5c = _s->f5c; _d->f60 = _s->f60; _d->f64 = _s->f64; _d->blk68 = _s->blk68; _d->fc0 = _s->fc0; for (int _i = 0; _i < 15; _i++) _d->slots[_i] = _s->slots[_i]; lom_cst(8, &(_d->f538),  (lom_cld(8, &(_s->f538)))); _d->f53c = _s->f53c; _d->f540 = _s->f540; _d->f544 = _s->f544; _d->f548 = _s->f548; _d->f54c = _s->f54c; _d->f550 = _s->f550; _d->f554 = _s->f554; _d->f558 = _s->f558; _d->blk55c = _s->blk55c; _d->blk568 = _s->blk568; lom_cst(8, &(_d->f58c),  (lom_cld(8, &(_s->f58c)))); _d->f590 = _s->f590; _d->f594 = _s->f594; lom_cst(8, &(_d->f598),  (lom_cld(8, &(_s->f598)))); _d->f59c = _s->f59c; _d->f5a0 = _s->f5a0; _d->f5a4 = _s->f5a4; _d->f5a8 = _s->f5a8; _d->f5ac = _s->f5ac; lom_cst(8, &(_d->f5b0),  (lom_cld(8, &(_s->f5b0)))); _d->f5b4 = _s->f5b4; _d->f5b8 = _s->f5b8; _d->f5bc = _s->f5bc; _d->f5c0 = _s->f5c0; _d->f5c4 = _s->f5c4; _d->f5c8 = _s->f5c8; _d->f5cc = _s->f5cc; _d->f5d0 = _s->f5d0; _d->f5d4 = _s->f5d4; _d->f5d8 = _s->f5d8; } while (0);
                lom_cst(8, &((*(int *)((char *)this + (24312)))),  ((lom_cld(8, &((p1)->base.d[(20)])))));
                lom_cst(8, &((*(int *)((char *)this + (24320)))),  (-1));
            }
            goto L45fc89;
        }
        if (tot == 0) {
            EF(int, 168088) = 3;
            EXEC(EF(unsigned, 166720), EF(int, 166728));
            goto L45fc89;
        }
    }
    if (k2 == 0) {
        if (k3 == 0)
            EF(int, 168088) = 1;
        else
            EF(int, 168088) = 2;
    } else {
        EF(int, 168088) = 4;
        do { GameScript *_vm = g_vm_5a7b78; LOM_PUSH_FIELDS(_vm, (1), (((((AQ *)((char *)this + (2568))))->base.d[(20)]))); } while (0);
        do { GameScript *_vm = g_vm_5a7b78; LOM_PUSH_FIELDS(_vm, (1), (PF(k2, int, 80))); } while (0);
        obj = PF(k2, AQ *, 144);
        if (obj == 0) {
            EXEC(EF(unsigned, 166640), EF(int, 166648));
            p1->f4225a0(k2, 1);
            obj = PF(k2, AQ *, 144);
            do { AQ *_d = (((AQ *)((char *)this + (2568)))); AQ *_s = (obj); _d->base = _s->base; lom_cst(8, &(_d->base.d[(22)]),  (0)); lom_cst(8, &(_d->f44),  (lom_cld(8, &(_s->f44)))); lom_cst(8, &(_d->f48),  (lom_cld(8, &(_s->f48)))); lom_cst(8, &(_d->unit_count),  (lom_cld(8, &(_s->unit_count)))); lom_cst(8, &(_d->f50),  (lom_cld(8, &(_s->f50)))); lom_cst(8, &(_d->f54),  (lom_cld(8, &(_s->f54)))); lom_cst(8, &(_d->f58),  (lom_cld(8, &(_s->f58)))); _d->f5c = _s->f5c; _d->f60 = _s->f60; _d->f64 = _s->f64; _d->blk68 = _s->blk68; _d->fc0 = _s->fc0; for (int _i = 0; _i < 15; _i++) _d->slots[_i] = _s->slots[_i]; lom_cst(8, &(_d->f538),  (lom_cld(8, &(_s->f538)))); _d->f53c = _s->f53c; _d->f540 = _s->f540; _d->f544 = _s->f544; _d->f548 = _s->f548; _d->f54c = _s->f54c; _d->f550 = _s->f550; _d->f554 = _s->f554; _d->f558 = _s->f558; _d->blk55c = _s->blk55c; _d->blk568 = _s->blk568; lom_cst(8, &(_d->f58c),  (lom_cld(8, &(_s->f58c)))); _d->f590 = _s->f590; _d->f594 = _s->f594; lom_cst(8, &(_d->f598),  (lom_cld(8, &(_s->f598)))); _d->f59c = _s->f59c; _d->f5a0 = _s->f5a0; _d->f5a4 = _s->f5a4; _d->f5a8 = _s->f5a8; _d->f5ac = _s->f5ac; lom_cst(8, &(_d->f5b0),  (lom_cld(8, &(_s->f5b0)))); _d->f5b4 = _s->f5b4; _d->f5b8 = _s->f5b8; _d->f5bc = _s->f5bc; _d->f5c0 = _s->f5c0; _d->f5c4 = _s->f5c4; _d->f5c8 = _s->f5c8; _d->f5cc = _s->f5cc; _d->f5d0 = _s->f5d0; _d->f5d4 = _s->f5d4; _d->f5d8 = _s->f5d8; } while (0);
            lom_cst(8, &((*(int *)((char *)this + (24312)))),  ((lom_cld(8, &((obj)->base.d[(20)])))));
            lom_cst(8, &((*(int *)((char *)this + (24320)))),  (-1));
            f45d090(((AQ *)((char *)this + (2568))));
        } else {
            do { AQ *_d = (((AQ *)((char *)this + (4984)))); AQ *_s = (obj); _d->base = _s->base; lom_cst(8, &(_d->base.d[(22)]),  (0)); lom_cst(8, &(_d->f44),  (lom_cld(8, &(_s->f44)))); lom_cst(8, &(_d->f48),  (lom_cld(8, &(_s->f48)))); lom_cst(8, &(_d->unit_count),  (lom_cld(8, &(_s->unit_count)))); lom_cst(8, &(_d->f50),  (lom_cld(8, &(_s->f50)))); lom_cst(8, &(_d->f54),  (lom_cld(8, &(_s->f54)))); lom_cst(8, &(_d->f58),  (lom_cld(8, &(_s->f58)))); _d->f5c = _s->f5c; _d->f60 = _s->f60; _d->f64 = _s->f64; _d->blk68 = _s->blk68; _d->fc0 = _s->fc0; for (int _i = 0; _i < 15; _i++) _d->slots[_i] = _s->slots[_i]; lom_cst(8, &(_d->f538),  (lom_cld(8, &(_s->f538)))); _d->f53c = _s->f53c; _d->f540 = _s->f540; _d->f544 = _s->f544; _d->f548 = _s->f548; _d->f54c = _s->f54c; _d->f550 = _s->f550; _d->f554 = _s->f554; _d->f558 = _s->f558; _d->blk55c = _s->blk55c; _d->blk568 = _s->blk568; lom_cst(8, &(_d->f58c),  (lom_cld(8, &(_s->f58c)))); _d->f590 = _s->f590; _d->f594 = _s->f594; lom_cst(8, &(_d->f598),  (lom_cld(8, &(_s->f598)))); _d->f59c = _s->f59c; _d->f5a0 = _s->f5a0; _d->f5a4 = _s->f5a4; _d->f5a8 = _s->f5a8; _d->f5ac = _s->f5ac; lom_cst(8, &(_d->f5b0),  (lom_cld(8, &(_s->f5b0)))); _d->f5b4 = _s->f5b4; _d->f5b8 = _s->f5b8; _d->f5bc = _s->f5bc; _d->f5c0 = _s->f5c0; _d->f5c4 = _s->f5c4; _d->f5c8 = _s->f5c8; _d->f5cc = _s->f5cc; _d->f5d0 = _s->f5d0; _d->f5d4 = _s->f5d4; _d->f5d8 = _s->f5d8; } while (0);
            EXEC(EF(unsigned, 166656), EF(int, 166664));
        }
    }
L45fc89:
    if (flag != 0 || EF(int, 168936) != 0)
        EXEC(g_5a7c44, g_5a7c48);
    if (g_5a7d90[local_player_record_index].f0 == ((AQ *)((char *)this + (2568)))->f48)
        EXEC(EF(unsigned, 408), EF(int, 416));
    if (-1 < sel) {
        n = -1;
        if (g_5a7d90[local_player_record_index].f0 == ((AQ *)((char *)this + (2568)))->f48) {
            if (((AQ *)((char *)this + (2568)))->unit_count < 1) {
                if (0 < ((AQ *)((char *)this + (12232)))->unit_count)
                    n = (lom_cld(8, &((((AQ *)((char *)this + (12232))))->base.d[(20)])));
            } else {
                n = (lom_cld(8, &((((AQ *)((char *)this + (2568))))->base.d[(20)])));
            }
        } else if (((AQ *)((char *)this + (4984)))->unit_count < 1) {
            if (0 < ((AQ *)((char *)this + (14648)))->unit_count)
                n = (lom_cld(8, &((((AQ *)((char *)this + (14648))))->base.d[(20)])));
        } else {
            n = (lom_cld(8, &((((AQ *)((char *)this + (4984))))->base.d[(20)])));
        }
        ((RecM *)&g_5a7d90[local_player_record_index])->f52bb10(sel, n);
    }
    g_5a9ddc.f4ba870();
    f53a090(message_format_buffer, "Combat outcome: turn %d player %d vs %d\r\n", (*(int *)((char *)this + (32140))), ((AQ *)((char *)this + (2568)))->f48, ((AQ *)((char *)this + (4984)))->f48);
    f53a090(message_format_buffer, "Survivors: atk units=%2d id=%3d, def units=%2d id=%3d\r\n", ((AQ *)((char *)this + (2568)))->unit_count, ((((AQ *)((char *)this + (2568))))->base.d[(20)]), ((AQ *)((char *)this + (4984)))->unit_count, ((((AQ *)((char *)this + (4984))))->base.d[(20)]));
    f53a090(message_format_buffer, "Dead:      atk units=%2d id=%3d, def units=%2d id=%3d\r\n", ((AQ *)((char *)this + (7400)))->unit_count, ((((AQ *)((char *)this + (7400))))->base.d[(20)]), ((AQ *)((char *)this + (9816)))->unit_count, ((((AQ *)((char *)this + (9816))))->base.d[(20)]));
    f53a090(message_format_buffer, "Retreated: atk units=%2d id=%3d, def units=%2d id=%3d\r\n", ((AQ *)((char *)this + (12232)))->unit_count, ((((AQ *)((char *)this + (12232))))->base.d[(20)]), ((AQ *)((char *)this + (14648)))->unit_count, ((((AQ *)((char *)this + (14648))))->base.d[(20)]));
    f53a090(message_format_buffer, "Prisoner:  atk units=%2d id=%3d, def units=%2d id=%3d\r\n", ((AQ *)((char *)this + (17064)))->unit_count, ((((AQ *)((char *)this + (17064))))->base.d[(20)]), ((AQ *)((char *)this + (19480)))->unit_count, ((((AQ *)((char *)this + (19480))))->base.d[(20)]));
    char *plA = (((((AQ *)((char *)this + (2568)))->f48) < 0 || (((AQ *)((char *)this + (2568)))->f48) > 15) ? (char *)0 : (char *)this + ((lom_ix((((AQ *)((char *)this + (2568)))->f48) * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256));
    char *plB = (((((AQ *)((char *)this + (4984)))->f48) < 0 || (((AQ *)((char *)this + (4984)))->f48) > 15) ? (char *)0 : (char *)this + ((lom_ix((((AQ *)((char *)this + (4984)))->f48) * 0x1d84) - 0) / 7556 * 8384 + 0) + (32256));
    int o1, o2, o3, o4;
    ((PLQ *)plA)->f4bbb70(&o2, &o1);
    ((PLQ *)plB)->f4bbb70(&o4, &o3);
    ((TLQ *)((char *)this + ( 31312 )))->tick_alarm_list_run(g_vm_5a7b78, EF(int, 32144), 2);
    if (lk == 0 && flag != 0 && tsp != 0) {
        n = EF(int, 166744);
        if (n < 0)
            tsp->flags |= 0x100;
        else
            tsp->els[n].b |= 1;
    }
    if (p6 != 0) {
        int cnt = 0;
        short *pp = p6;
        for (n = 10; n != 0; n--) {
            if (*pp != -1)
                cnt++;
            pp++;
        }
        TSQ *t2 = (TSQ *)find(idB, 1);
        if (t2 != 0) {
            if (t2->els != 0)
                delete[] t2->els;
            if (cnt < 2) {
                t2->els = 0;
            } else {
                t2->cnt = (short)cnt - 1;
                t2->els = new SpEl[cnt - 1];
            }
            char *nm = ((XS *)&g_5cd358)->f4b9570(0x44, *p6);
            void *fp = f539610(nm, str_fopen_rb);
            if (fp == 0)
                return 0;
            eng_fread(&idB, 4, 1, fp);
            if (idB < 1) {
                AQ *a = (AQ *)t2->f58;
                if (a != 0 && a->f48 != ((AQ *)((char *)this + (2568)))->f48) {
                    if (a != 0)
                        lom_delete((ArmyC *)a);
                    t2->f58 = 0;
                }
            } else {
                int rd;
                eng_fread(&rd, 4, 1, fp);
                ArmyC *na = new ArmyC;
                t2->f58 = na;
                ((ArmyRd *)na)->f4122a0(fp);
            }
            eng_free(fp);
            f53a790(nm);
            if ((*p7 & 1) == 0)
                lom_cst(8, &(t2->flags),  (t2->flags & 0xfffffeff));
            else
                lom_cst(8, &(t2->flags),  (t2->flags | 0x100));
            if (1 < cnt) {
                n = cnt - 1;
                short *pb = p6;
                short *pc = p7;
                int j = 0;
                do {
                    pb++;
                    pc++;
                    t2->els[j].a = (int)*pb;
                    t2->els[j].c = 0;
                    t2->els[j].b = (int)*pc;
                    if (*pb != -1) {
                        char *nm2 = ((XS *)&g_5cd358)->f4b9570(0x44, *pb);
                        void *fp2 = f539610(nm2, str_fopen_rb);
                        if (fp2 != 0) {
                            eng_fread(&idB, 4, 1, fp2);
                            if (idB == 0) {
                                if (t2->els[j].c != 0)
                                    lom_delete(t2->els[j].c);
                                t2->els[j].c = 0;
                                t2->els[j].b = 1;
                            } else {
                                int rd;
                                t2->els[j].c = new ArmyC;
                                lom_cst(8, &((*(int *)((char *)(t2->els[j].c) + (56)))),  ((lom_cld(8, &PF(t2, int, 56)))));
                                lom_cst(8, &((*(int *)((char *)(t2->els[j].c) + (80)))),  ((lom_cld(8, &PF(t2, int, 80)))));
                                PF(t2->els[j].c, unsigned, 96) |= 0x1000000;
                                eng_fread(&rd, 4, 1, fp2);
                                ((ArmyRd *)t2->els[j].c)->f4122a0(fp2);
                            }
                            eng_free(fp2);
                            f53a790(nm2);
                        }
                    }
                    j++;
                    n--;
                } while (n != 0);
            }
        }
    }
    ((PLQ *)plA)->f4c1060(LOM_45D_DELTA(p8));
    ((PLQ *)plB)->f4c1060(LOM_45D_DELTA(p9));
    return ret;
}
