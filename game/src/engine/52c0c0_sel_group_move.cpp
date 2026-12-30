#include "../../include/lom/unit.h"
extern int local_player_record_index;
#include "../../include/lom/lp64.h"
extern int g_5a8078[];
extern int current_player;
extern char g_583100;
extern signed char military_selection_mode;
extern int net_multiplayer_flag;
struct __attribute__((aligned(8))) E4Gu {
    char p00[0x1c];
    char lom_gap_0[28]; int f1c;
    char lom_gap_1[4]; char p20[0x28 - 0x20];
    char lom_gap_2[8]; int f28;
    char lom_gap_3[4]; char p2c[4];
    char lom_gap_4[4]; unsigned f30;
    char lom_gap_5[4]; char p34[0x44 - 0x34];
    char lom_gap_6[16]; int f44;
    char lom_gap_7[4]; int f48;
    char lom_gap_8[4]; char p4c[0x54 - 0x4c];
    char lom_gap_9[8]; int f54;
    char lom_gap_10[4]; char p58[0x5ac - 0x58];
    char lom_gap_11[820]; signed char f5ac;
    int army_is_prisoner() __asm__("__ZN5G8Ent16army_is_prisonerEv");
    int f420560() __asm__("__ZN4Self14army_tu_420560Ev");
    int f420580() __asm__("__ZN6ArmyQL18army_player_420580Ev");
    int f420620() __asm__("__ZN6ArmySl17army_slot0_420620Ev");
    int f52bf50() __asm__("__ZN5G12Z37f52bf50Ev");
    int f41ed80(int v) __asm__("__ZN7A41ed8016army_play_speechEi");
    void *f431160(int v) __asm__("__ZN16G2aSlotArr43116027ui_find_first_active_431160Ei");
};
struct E4Gq {
    E4Gu *f485080(int id, int k) __asm__("__ZN9GameState11lookup_armyEii");
    void *f482ac0(int id, int k) __asm__("__ZN9GameState4findEii");
    void f404d50(int a, int b) __asm__("__lom_abi_3017e1425d");
    void f404da0(int a, int b) __asm__("__lom_abi_c0e99eda4e");
    int f47c570(int *p, int z) __asm__("__lom_abi_65d8558cfc");
};
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/game/records/EntityClass.h"
#include "../../include/lom/types/entity.h"
#include "../../include/lom/types/aux_base.h"
#include "../../include/lom/types/entity_table.h"
#include "../../include/lom/types/cell.h"
#include "../../include/lom/types/loc.h"
#include "../../include/lom/game/records/TileDefs.h"
#include "../../include/lom/types/map.h"
#include "../../include/lom/types/res_mgr.h"
#include "../../include/lom/game/records/LocObs_2.h"
#include "../../include/lom/game/records/MapGuard.h"
#include "../../include/lom/game/records/Rec1k.h"
#include "../../include/lom/types/player.h"
#include "../../include/lom/types/map.h"
struct __attribute__((aligned(8))) E4Gm : Map {
    int f4a51c0(int a, int b) __asm__("__ZN3Map9loc_indexEii");
    LOM_VPI f4a8330(int id, int k) __asm__("__ZN3Map17loc_find_of_classEii");
    void f4a9a60(unsigned *p, int id) __asm__("__ZN3Map12get_flagwordEPji");
    int f4a8b50(int a, int b) __asm__("__ZN3Map9directionEii");
    int f4a4c70(int a, int d, int x) __asm__("__ZN3Map8loc_stepEiii");
    int f4a6e60(int a, int b) __asm__("__ZN3Map7find_idEii");
};
struct E4Gr {
    int f454fc0(int a, int b) __asm__("__lom_abi_80bfe4a750");
    int f4550e0(int a) __asm__("__lom_abi_517baa43f1");
};
struct E4Gl {
    void f4fbb10(int a, int b) __asm__("__ZN5E3Lst19lst_activate_4fbb10Eii");
};
struct E4Gp {
    int a, b, c, d;
    short e;
    char f;
    int pk[11];
};
struct E4Gf {
    int f1e0;
    unsigned f1dc;
    int gi;
    int skip;
    int k2;
    int e1cc;
    E4Gp P;
    int arr0[98];
};
struct E4Gi {
    int a;
    int id;
    int fl;
};
struct E4Gg {
    int f0;
    char p04[0x14 - 4];
    E4Gi r[30];
    int f52bd80(int a, int b) __asm__("__lom_abi_845f12e34f");
    E4Gu *f52be20() __asm__("__ZN4D2Bq7bt_pickEv");
    int f52c010(int *p) __asm__("__ZN4D2Cc10tick_cacheEP4D2Ck");
    int sel_group_move(int p1, int p2, int p3, int p4, int p5);
};
extern E4Gq g_5aa12c;
extern E4Gm g_5ae958;
extern E4Gr g_5ae8e8;
extern E4Gl map_entity_table;
extern int __cdecl f52bf80(const void *a, const void *b) __asm__("__Z10g12_52bf80PiS_");
extern void __cdecl f53a320(void *base, int n, int sz, int (__cdecl *cmp)(const void *, const void *));
int E4Gg::sel_group_move(int p1, int p2, int p3, int p4, int p5)
{
    int cnt = 0;
    int sel;
    if (p5 != 0)
        sel = g_5ae958.f4a51c0(p1, p2);
    else
        sel = f52bd80(p1, p2);
    int first = -1;
    int cc = -2;
    int tn, sx, sy, tcnt;
    E4Gf F;
    F.e1cc = 0;
    F.skip = 0;
    F.gi = 0;
    F.P.b = 0;
    F.P.c = 0;
    F.P.d = 0;
    F.P.e = 0;
    F.P.f = 0;
    int *arr = &F.arr0[48];
    if (g_5a8078[local_player_record_index * 0x100] == 3) {
        int *r4 = (int *)g_5ae958.f4a8330(sel, 1);
        if (r4 != 0 && (*(unsigned char *)((char *)r4 + (96)) & 0x40) != 0)
            F.skip = 1;
        f53a320(&r[0], 30, 12, f52bf80);
        int *lp = &r[0].id;
        tn = -2;
        sx = 0;
        sy = 0;
        tcnt = 0;
        int *grp = arr;
        int k = 30;
        do {
            E4Gu *u = g_5aa12c.f485080(*lp, 0x2f);
            if (u != 0 && u->f48 == f0 && u->army_is_prisoner() == 0 && (u->f48 == current_player || u->f420560() == 0) && u->f1c != sel &&
                (F.f1e0 = lom_cld(8, &(u->f1c)), (u->f30 & 0x40000000) == 0)) {
                int d = u->f52bf50();
                if (tn != d || (6 < cnt + 1 && cc != u->f5ac)) {
                    cnt = 0;
                    grp++;
                    tn = d;
                }
                cc = u->f5ac;
                int id = u->f1c;
                cnt++;
                grp[-1] = cnt;
                sx += id % g_5ae958.lw;
                sy += id / g_5ae958.lw;
                tcnt++;
            }
            lp += 3;
            k--;
        } while (k != 0);
        if (tcnt != 0)
            F.f1e0 = g_5ae958.f4a51c0(sx / tcnt, sy / tcnt);
        g_5ae958.f4a9a60(&F.f1dc, sel);
        if ((F.f1dc & 0x200000) != 0)
            F.P.a = g_5ae8e8.f454fc0(sel, tcnt);
    }
    tn = -2;
    cc = -2;
    tcnt = 0;
    int f1d8 = 0;
    int *grp2 = arr;
    int *lp2 = &r[0].id;
    F.k2 = 30;
    int ret = F.e1cc;
    do {
        E4Gu *u = g_5aa12c.f485080(*lp2, 0x2f);
        if (u != 0 && u->f48 == f0 && u->army_is_prisoner() == 0 && (u->f48 == current_player || u->f420560() == 0) &&
            u->f1c != sel && (u->f30 & 0x40000000) == 0 &&
            (g_5aa12c.f485080(*lp2, 0x2f) != 0 || lp2[1] != 0)) {
            if (u->f420580() == 0) {
                int *rec = F.P.pk;
                rec[0] = *lp2;
                rec[2] = lp2[1];
                if (rec[2] == 0)
                    rec[2] = -1;
                rec[4] = lom_cld(8, &(u->f1c));
                rec[6] = -(p3 != 0) & 0x40;
                rec[8] = 0;
                rec[5] = sel;
                if (p3 == 0) {
                    rec[1] = -1;
                } else {
                    int c = g_5ae958.f4a6e60(p1, p2);
                    E4Gu *w = g_5aa12c.f485080(c, 0x2f);
                    if (w == 0) {
                        lom_uptr v = LOM_P2U(g_5aa12c.f482ac0(c, 7));
                        if (v != 0)
                            w = (E4Gu *)g_5aa12c.f482ac0(*(int *)(v + (136)), 0);
                        if (w == 0) {
                            rec[1] = -1;
                            goto L68e;
                        }
                    }
                    rec[1] = lom_cld(8, &(w->f28));
                }
            L68e:
                rec[7] = -1;
                if (p4 == 0 && g_5a8078[local_player_record_index * 0x100] != 3 && g_5a8078[local_player_record_index * 0x100] != 8)
                    rec[6] |= 8;
                if (f52c010(rec) == 0)
                    g_5aa12c.f47c570(rec, 0);
            } else {
                if (first < 0) {
                    if (F.f1e0 == sel)
                        first = lom_cld(8, &(u->f44));
                    else
                        first = g_5ae958.f4a8b50(F.f1e0, sel);
                }
                int cur = sel;
                if (F.skip == 0) {
                    int d = u->f52bf50();
                    if (tn != d || (6 < tcnt + 1 && cc != u->f5ac)) {
                        F.gi += 2;
                        grp2++;
                        tcnt = 0;
                        tn = d;
                    }
                    cc = u->f5ac;
                    if (2 < F.gi) {
                        int n = F.gi - 2;
                        do {
                            cur = g_5ae958.f4a4c70(cur, (first - 4U) & 7, u->f54);
                            n--;
                        } while (n != 0);
                    }
                    int n = grp2[-1] >> 1;
                    if (0 < n) {
                        do {
                            cur = g_5ae958.f4a4c70(cur, (first - 2U) & 7, u->f54);
                            n--;
                        } while (n != 0);
                    }
                    if (0 < tcnt) {
                        int n2 = tcnt;
                        do {
                            cur = g_5ae958.f4a4c70(cur, (first + 2U) & 7, u->f54);
                            n2--;
                        } while (n2 != 0);
                    }
                }
                E4Gu *w = f52be20();
                if (w != 0)
                    w->f41ed80(0x18);
                if (g_583100 == 2) {
                    if (u->f420620() == 0 && (military_selection_mode != 1 || u->f431160(0) != 0)) {
                        int t = f1d8;
                        if ((F.f1dc & 0x200000) != 0 && f1d8 < F.P.a) {
                            int v = g_5ae8e8.f4550e0(f1d8);
                            if (v != -1)
                                cur = v;
                            f1d8 = t + 1;
                        }
                        if (net_multiplayer_flag == 0)
                            g_5aa12c.f404da0(*lp2, cur);
                        else
                            g_5aa12c.f404d50(*lp2, cur);
                    }
                } else if (military_selection_mode != 1 || u->f431160(0) != 0) {
                    g_5aa12c.f404d50(*lp2, cur);
                }
                tcnt++;
                if (g_5a8078[local_player_record_index * 0x100] == 3)
                    map_entity_table.f4fbb10(cur, u->f28);
            }
            ret = 1;
            lp2[1] = 0;
        }
        lp2 += 3;
        F.k2--;
        if (F.k2 == 0)
            return ret;
    } while (1);
}
