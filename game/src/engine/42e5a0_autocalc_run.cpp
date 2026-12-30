extern "C" void *memmove(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
static const int lom_cn0[] = {0,8,16,24,32,40,48,56,64,72,80,88,96,104,112,120,128};
static const int lom_cn1[] = {0,8,16,24,32,40,48,56,64,72,80,88,96,104,112,120,128,136,144,152,160,168,176,200,208,216,224,232,240,248,256,264,272,280,288,296,304,312,320,328,336,344,352,360,368,384,416,424,432,440,448,456,464,504,536,544,552,560,568,576,584,624,656,664,672,680,688,696,704,744,776,784,792,800,808,816,824,864,896,904,912,920,928,936,944,984,1016,1024,1032,1040,1048,1056,1064,1104,1136,1144,1152,1160,1168,1176,1184,1224,1256,1264,1272,1280,1288,1296,1304,1344,1376,1384,1392,1400,1408,1416,1424,1464,1496,1504,1512,1520,1528,1536,1544,1584,1616,1624,1632,1640,1648,1656,1664,1704,1736,1744,1752,1760,1768,1776,1784,1824,1856,1864,1872,1880,1888,1896,1904,1944,1976,1984,1992,2000,2008,2016,2024,2064,2096,2104,2112,2120,2128,2136,2144,2184,2224,2232,2240,2248,2256,2264,2272,2280,2288,2296,2304,2312,2320,2336,2368,2416,2424,2432,2440,2448,2456,2464,2472,2480,2488,2496,2504,2512,2520,2528,2536,2544,2552,2560,2568,2576,2584,2592,2616,2624,2632,2640,2648,2656,2664,2672,2680,2688,2696,2704,2712,2720,2728,2736,2744,2752,2760,2768,2776,2784,2800,2832,2840,2848,2856,2864,2872,2880,2920,2952,2960,2968,2976,2984,2992,3000,3040,3072,3080,3088,3096,3104,3112,3120,3160,3192,3200,3208,3216,3224,3232,3240,3280,3312,3320,3328,3336,3344,3352,3360,3400,3432,3440,3448,3456,3464,3472,3480,3520,3552,3560,3568,3576,3584,3592,3600,3640,3672,3680,3688,3696,3704,3712,3720,3760,3792,3800,3808,3816,3824,3832,3840,3880,3912,3920,3928,3936,3944,3952,3960,4000,4032,4040,4048,4056,4064,4072,4080,4120,4152,4160,4168,4176,4184,4192,4200,4240,4272,4280,4288,4296,4304,4312,4320,4360,4392,4400,4408,4416,4424,4432,4440,4480,4512,4520,4528,4536,4544,4552,4560,4600,4640,4648,4656,4664,4672,4680,4688,4696,4704,4712,4720,4728,4736,4752,4784};
#include "../../include/lom/maps/offmap19.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/gsoff.h"
#include "../../include/lom/uslot.h"
#include "../../include/lom/types/c_g11id.h"
#ifdef __LP64__
#define G1D_FIRST(h) ((int *)lom_urow(h, 0))
#define G1D_SLOT(h, i) ((int *)lom_urow(h, i))
#define G1D_NEXT(p) ((p) = (int *)lom_urow_step(p, 1))
#define G1D_F(p, o) (*lom_uword(p, o))
#define G1D_P(p, o) (*lom_uref(p, o))
#else
#define G1D_FIRST(h) ((h) + 0x31)
#define G1D_SLOT(h, i) ((h) + 0x31 + (i) * 0x13)
#define G1D_NEXT(p) ((p) += 0x13)
#define G1D_F(p, o) ((p)[(o) / 4])
#define G1D_P(p, o) ((p)[(o) / 4])
#endif
struct G1DVm3 : GameScript {};
struct G1DEL {
    void *f4fbe60(void *prev, int z) __asm__("__ZN5G10Fl26entity_table_next_of_classEP5G10Fei");
    void f4f7960() __asm__("__Z17team_flags_4f7960v");
};
struct G1DEn3 {
    int f420620() __asm__("__ZN6ArmySl17army_slot0_420620Ev");
    void f41efa0(int) __asm__("__ZN5Ent4114army_set_stateEi");
};
struct G1DUS {
    unsigned *unit_get_figure_group() __asm__("__ZN5G12Sl21unit_get_figure_groupEv");
};
struct G1DSn3 : ArmyUnit {
    int autocalc_run(G1DVm3 *vm, int p2);
};
extern G1DEL map_entity_table;
extern G1DCmb g_5aa12c;
#ifdef __LP64__
void *__cdecl f44b4f0(int) __asm__("__Z14rec_new_44b4f0i");
#else
int __cdecl f44b4f0(int);
#endif
#ifdef __LP64__
struct G2dNode;
struct G2dRec { lom_iptr vt; int kind; char lom_gap_0[4]; int f8; char lom_gap_1[4]; int fc; char lom_gap_2[4]; int f10; };
struct G2dK3 : G2dRec { int cnt[12]; G2dNode *head[6]; int ncols; };
#endif
static void g1d_cp(int *me, int *g, int a, int b)
{
    int i;
    for (i = a; i < b; i += 4)
        me[i / 4] = g[(i + 0x660) / 4];
}
static void g1d_hook(int *h, int *e, int *sl, int *un, int newslot)
{LOM_UNSHIFTED("src/eng/42e5a0_autocalc_run.cpp: view unknown step: A:__ZL8g1d_hookPiS_S_S_i@src/eng/42e5a0_autocalc_run.cpp:0 + 0x0 as A:__ZN5G12Sl21unit_get_figure_groupEv:t");
#ifdef __LP64__
    G1D_P(sl, 0x14) = (void *)(long)f44b4f0(3);
    unsigned *u8 = ((G1DUS *)sl)->unit_get_figure_group();
    lom_cst(lom_cnw(lom_cn0, 17, (char *)&(u8[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 0 + lom_ix(5 + u8[(34)]) * 4) - 0) / 4)]) - (char *)(u8) + 0), &(u8[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 0 + lom_ix(5 + u8[(34)]) * 4) - 0) / 4)]),  (e[(98)]));
    lom_cst(lom_cnw(lom_cn0, 17, (char *)&(u8[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 0 + lom_ix(0xb + u8[(34)]) * 4) - 0) / 4)]) - (char *)(u8) + 0), &(u8[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 0 + lom_ix(0xb + u8[(34)]) * 4) - 0) / 4)]),  (lom_cld(8, &(e[(106)]))));
    G1D_P(sl, 0x18) = 0;
    if (e[(108)] != 0)
        G1D_P(sl, 0x1c) = *lom_uref(lom_urow(e, 0), 0x1c);
    e[(48)] = u8[(34)];
    u8[(34)]++;
#else
    int *r = (int *)f44b4f0(3);
    sl[5] = (int)r;
    r[5 + r[0x11]] = e[0x32];
    r[0xb + r[0x11]] = e[0x37];
    sl[6] = 0;
    if (e[0x38] != 0)
        sl[7] = e[0x38];
    e[0x19] = r[0x11];
    r[0x11]++;
#endif
}
#ifdef __LP64__
extern ScriptValue lom_autocalc_proc;
extern "C" void SDL_Log(const char *fmt, ...);
extern char g_lom_pair[] __asm__("_g_5adc50");
extern int g_lom_level __asm__("_g_5af0f4");
/* f00 is the unit type, f04 hit points, f08 the stored strength, f10 experience in 8.8. */
struct LomSlot {
    int f00; char gap0[4]; int f04; char gap1[4]; int f08; int f0c; int f10;
    void *def, *eff;
    int f1c; char gap2[4]; int f20;
    char gap3[4]; unsigned flags;
};
static void ac_put(char *line, int cap, const char *fmt, ...)
{
    int n = (int)__builtin_strlen(line);
    __builtin_va_list ap;
    __builtin_va_start(ap, fmt);
    __builtin_vsnprintf(line + n, (size_t)(cap - n), fmt, ap);
    __builtin_va_end(ap);
}
/* Reads fields only: the script getters clear army flags, recompute hit points and run script procedures. */
static void ac_side(char *line, int cap, int id, const char *name, int *alive)
{
    ArmyUnit *u = ((GameState *)&g_5aa12c)->lookup_unit(id, 0x7f);
    *alive = 0;
    if (!u)
        return;
    ac_put(line, cap, " | %s owner %d%s units %d:", name, u->owner,
           u->owner == g_5a7d90[local_player_record_index].f0 ? " human" : "", u->unit_count);
    for (int i = 0; i < u->unit_count && i < 15; i++) {
        const LomSlot &r = *(const LomSlot *)&u->slots[i];
        int fate = -1;
        ((G1DArmyPair *)g_lom_pair)->autocalc_get_unit_fate(id == -13 ? 0 : 1, i, &fate);
        if (fate == 0 || fate == 4)
            ++*alive;
        ac_put(line, cap, " [type %d hp %d xp %d stored_str %d flags %u fate %d]", r.f00, r.f04, r.f10 >> 8, r.f08, r.flags, fate);
    }
}
void lom_autocalc_logged(GameScript *vm)
{
    static char line[6000];
    int a = 0, d = 0;
    line[0] = 0;
    ArmyUnit *site = ((GameState *)&g_5aa12c)->lookup_unit(-14, 0x7f);
    ac_put(line, sizeof line, "autocalc: difficulty %d site %d", g_lom_level, site ? site->location : -1);
    ac_side(line, sizeof line, -13, "before attacker", &a);
    ac_side(line, sizeof line, -14, "before defender", &d);
    vm->exec_checked(lom_autocalc_proc.tag, LOM_SVV(lom_autocalc_proc), 0);
    ac_side(line, sizeof line, -13, "after attacker", &a);
    ac_side(line, sizeof line, -14, "after defender", &d);
    ac_put(line, sizeof line, " | winner %s", a && !d ? "attacker" : d && !a ? "defender" : "neither");
    SDL_Log("%s", line);
}
#endif
int G1DSn3::autocalc_run(G1DVm3 *vm, int p2)
{
    int *me = (int *)this;
    int *g = (int *)&g_5aa12c;
    int *h1 = me + (604);
    int *h, *cnt, *R, *sl, *pu, *un;
    int c0, c1, fails, i, j, k, it, idx;
    void *ev;
    int *E;
#ifdef __LP64__
    if ((char)lom_autocalc_proc.tag == 0)
        return 0;
#else
    if (PF(this, char, 0xc30) == 0)
        return 0;
#endif
#ifdef __LP64__
    lom_army_copy(me, (char *)g + (2568), 2);
    lom_cst(8, &(me[(22)]),  (0));
    lom_cst(8, &(me[(626)]),  (0));
#else
    g1d_cp(me, g, 0, 0x2c);
    me[0xb] = 0;
    g1d_cp(me, g, 0x30, 0x5ac);
    PF(this, char, 0x5ac) = PF(&g_5aa12c, char, 0xc0c);
    g1d_cp(me, g, 0x5b0, 0x5c8);
    PF(this, char, 0x5c8) = PF(&g_5aa12c, char, 0xc28);
    g1d_cp(me, g, 0x5cc, 0x5d0);
    PF(this, char, 0x5d0) = PF(&g_5aa12c, char, 0xc30);
    g1d_cp(me, g, 0x5d4, 0x5d8);
    PF(this, char, 0x5d8) = PF(&g_5aa12c, char, 0xc38);
    g1d_cp(me, g, 0x5dc, 0x608);
    me[0x608 / 4] = 0;
    g1d_cp(me, g, 0x60c, 0xb88);
    PF(this, char, 0xb88) = PF(&g_5aa12c, char, 0x11e8);
    g1d_cp(me, g, 0xb8c, 0xba4);
    PF(this, char, 0xba4) = PF(&g_5aa12c, char, 0x1204);
    g1d_cp(me, g, 0xba8, 0xbac);
    PF(this, char, 0xbac) = PF(&g_5aa12c, char, 0x120c);
    g1d_cp(me, g, 0xbb0, 0xbb4);
    PF(this, char, 0xbb4) = PF(&g_5aa12c, char, 0x1214);
#endif
    ((G1DSn3 *)me)->army_tu_4117f0(0);
    ((G1DSn3 *)h1)->army_tu_4117f0(0);
    map_entity_table.f4f7960();
    c0 = c1 = 0;
    for (i = 0; i < 15; i++) {
        lom_cst(lom_cnw(lom_cn1, 362, (char *)&(me[(((lom_ix(0x31 + i * 0x13) * 4 - 196) / 76 * 120 + 384) / 4)]) - (char *)(me) + 0), &(me[(((lom_ix(0x31 + i * 0x13) * 4 - 196) / 76 * 120 + 384) / 4)]),  (-1));
        lom_cst(8, &(h1[(((lom_ix(0x31 + i * 0x13) * 4 - 196) / 76 * 120 + 384) / 4)]),  (-1));
    }
    fails = 0;
    for (ev = map_entity_table.f4fbe60(0, 0); ev != 0; ev = map_entity_table.f4fbe60(ev, 0)) {
        E = (int *)ev;
        idx = PF(ev, char, 2360);
        if (((G1DEn3 *)ev)->f420620() != 0) {
            h = 0;
        } else if (E[(36)] == g[(678)]) {
            cnt = &c0;
            h = me;
        } else if (E[(36)] != g[(1282)]) {
            if (p2 != 0)
                ((G1DEn3 *)ev)->f41efa0(8);
            E[(24)] |= 0x100;
            h = 0;
        } else {
            cnt = &c1;
            h = h1;
        }
        if (h == 0)
            continue;
        if ((E[(24)] & 0xd00) == 0)
            ++*cnt;
        if (idx < 0 || idx > 14) {
bad1:
            PF(ev, char, 2360) = (char)0xff;
            fails++;
        } else {
            pu = E + (96);
            un = ((G11Id *)pu)->f521e00();
            sl = G1D_SLOT(h, idx);
            if (sl[0] < 0) {
#ifdef __LP64__
                lom_urow_copy(sl, pu, 1);
#else
                for (k = 0; k < 0x13; k++)
                    sl[k] = pu[k];
#endif
                if (un[(95)] > 1)
                    g1d_hook(h, E, sl, un, idx);
            } else {
                unsigned *u8 = ((G1DUS *)sl)->unit_get_figure_group();
                if (sl[0] != pu[0] || u8 == 0)
                    goto bad1;
                if ((~E[(24)] & 0x100) != 0) {
                    lom_cst(lom_cnw(lom_cn0, 17, (char *)&(u8[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 0 + lom_ix(5 + u8[(34)]) * 4) - 0) / 4)]) - (char *)(u8) + 0), &(u8[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 0 + lom_ix(5 + u8[(34)]) * 4) - 0) / 4)]),  (E[(98)]));
                    lom_cst(lom_cnw(lom_cn0, 17, (char *)&(u8[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 0 + lom_ix(0xb + u8[(34)]) * 4) - 0) / 4)]) - (char *)(u8) + 0), &(u8[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 0 + lom_ix(0xb + u8[(34)]) * 4) - 0) / 4)]),  (lom_cld(8, &(E[(106)]))));
                    if (E[(108)] != 0)
                        G1D_P(sl, 0x1c) = G1D_P(G1D_FIRST(E), 0x1c);
                    E[(48)] = u8[(34)];
                    u8[(34)]++;
                    G1D_F(sl, 4) += E[( 98 )];
                }
            }
        }
    }
    if (c0 == 0 || c1 == 0) {
        ((G1DSn3 *)me)->army_tu_4117f0(1);
        ((G1DSn3 *)h1)->army_tu_4117f0(1);
        return 1;
    }
    if (fails > 0) {
        for (ev = map_entity_table.f4fbe60(0, 0); ev != 0; ev = map_entity_table.f4fbe60(ev, 0)) {
            E = (int *)ev;
            char c = PF(ev, char, 2360);
            if (((G1DEn3 *)ev)->f420620() != 0) {
                h = 0;
            } else {
                h = me;
                if (E[(36)] != g[(678)] && (h = h1, E[(36)] != g[(1282)])) {
                    if (p2 != 0)
                        ((G1DEn3 *)ev)->f41efa0(8);
                    E[(24)] |= 0x100;
                    h = 0;
                }
            }
            if (h != 0 && c < 0) {
                i = 0;
                sl = G1D_FIRST(h);
                do {
                    if (*sl < 0)
                        break;
                    i++;
                    G1D_NEXT(sl);
                } while (i < 15);
                if (i < 15) {
                    PF(ev, char, 2360) = (char)i;
                    un = ((G11Id *)(E + (96)))->f521e00();
                    sl = G1D_SLOT(h, i);
#ifdef __LP64__
                    lom_urow_copy(sl, E + (96), 1);
#else
                    for (k = 0; k < 0x13; k++)
                        sl[k] = E[0x31 + k];
#endif
                    if (un[(95)] > 1)
                        g1d_hook(h, E, sl, un, i);
                }
            }
        }
    }
    it = 0;
    for (;;) {
        h = (it == 0) ? me : h1;
        i = 0;
        sl = G1D_FIRST(h);
        do {
            if (*sl < 0) {
                int last = -1;
                int jj;
                int *s2 = sl;
                for (jj = i + 1; jj < 15; jj++) {
                    G1D_NEXT(s2);
                    if (*s2 >= 0)
                        last = jj;
                }
                if (last < 0) {
                    lom_cst(8, &(h[(38)]),  (i));
                    break;
                }
                for (ev = map_entity_table.f4fbe60(0, 0); ev != 0; ev = map_entity_table.f4fbe60(ev, 0)) {
                    if (PF(ev, int, 144) == h[( 36 )] && PF(ev, char, 2360) == last)
                        PF(ev, char, 2360) = (char)i;
                }
                s2 = G1D_SLOT(h, last);
#ifdef __LP64__
                lom_urow_copy(sl, s2, 1);
                G1D_P(s2, 0x18) = 0;
                G1D_P(s2, 0x1c) = 0;
                G1D_P(s2, 0x14) = 0;
#else
                for (k = 0; k < 0x13; k++)
                    sl[k] = s2[k];
                s2[6] = 0;
                s2[7] = 0;
                s2[5] = 0;
#endif
                lom_cst(8, &(s2[0]),  (-1));
            }
            i++;
            G1D_NEXT(sl);
        } while (i < 15);
        it++;
        if (it > 1) {
#ifdef __LP64__
            int *R0 = ((G1DArmyPair *)me)->u;
            int *R1 = ((G1DArmyPair *)me)->v;
#else
            int *R0 = me + 0xbb8 / 4;
            int *R1 = me + 0xbf4 / 4;
#endif
            for (i = 0; i < 15; i++) {
                R0[i] = 0;
                R1[i] = 0;
            }
            for (it = 0; it < 2; it++) {
                R = (it == 0) ? R0 : R1;
                h = (it == 0) ? me : h1;
                for (i = 0; i < h[(38)]; i++) {
                    for (ev = map_entity_table.f4fbe60(0, 0); ev != 0; ev = map_entity_table.f4fbe60(ev, 0)) {
                        if (PF(ev, int, 144) == h[( 36 )] && PF(ev, char, 2360) == i) {
                            unsigned fl = PF(ev, unsigned, 96);
                            int v;
                            if ((~fl & 0x100) == 0)
                                v = 1;
                            else if ((fl & 0x400) == 0)
                                v = 4 - ((fl & 0x800) != 0);
                            else
                                v = 2;
                            if (R[i] == 0 || R[i] != 2)
                                R[i] = v;
                        }
                    }
                }
            }
            for (i = 0; i < 15; i++) {
                if (R0[i] == 4)
                    R0[i] = 0;
                if (R1[i] == 4)
                    R1[i] = 0;
            }
            lom_cst(8, &(me[(20)]),  (-13));
            lom_cst(8, &(me[(624)]),  (-14));
#ifdef __LP64__
            lom_autocalc_logged(vm);
#else
            vm->exec_checked(me[0xc30 / 4], LOM_SVI32(me[0xc34 / 4]), 0);
#endif
            for (it = 0; it < 2; it++) {
                R = (it == 0) ? R0 : R1;
                h = (it == 0) ? me : h1;
                sl = G1D_FIRST(h);
                for (i = 0; i < h[( 38 )]; i++, G1D_NEXT(sl)) {
                    for (ev = map_entity_table.f4fbe60(0, 0); ev != 0; ev = map_entity_table.f4fbe60(ev, 0)) {
                        E = (int *)ev;
                        if (E[( 36 )] == h[( 36 )] && PF(ev, char, 2360) == i && (~E[( 24 )] & 0x100) != 0 &&
                            (E[(24)] & 0xc00) == 0) {
                            int v1 = G1D_F(sl, 4);
                            int rr = R[i];
                            un = ((G11Id *)(E + (96)))->f521e00();
                            if (un != 0 && un[(95)] > 1) {
                                unsigned *u8 = ((G1DUS *)sl)->unit_get_figure_group();
                                if (u8 == 0)
                                    v1 = (v1 - 1 + un[(95)]) / un[(95)];
                                else
#ifdef __LP64__
                                    v1 = ((G2dK3 *)u8)->cnt[E[(48)] * 2];
#else
                                    v1 = u8[5 + E[0x19]];
#endif
                                if (v1 < 1)
                                    rr = 1;
                            }
                            E[(98)] = v1;
                            if (rr == 1) {
                                if (p2 != 0)
                                    ((G1DEn3 *)ev)->f41efa0(8);
                                E[(24)] |= 0x100;
                            } else if (rr == 2) {
                                E[(24)] |= 0x400;
                            } else if (rr == 3) {
                                E[(24)] |= 0x800;
                            }
                        }
                    }
                }
            }
            ((G1DSn3 *)me)->army_tu_4117f0(1);
            ((G1DSn3 *)h1)->army_tu_4117f0(1);
            return 1;
        }
    }
}
