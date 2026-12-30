extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
static const int lom_cn0[] = {0,8,16,24,32,40,48,56,64,72,80,88,96,104,112,120,128};
#include "../../include/lom/maps/offmap213.h"

#include "../../include/lom/maps/offmap19.h"

#include "../../include/lom/uslot.h"
extern int local_player_record_index;
extern int g_5a8078[];
extern int combat_attacker_player;
extern int combat_defender_player;
struct __attribute__((aligned(8))) E4Cn {
    int d[5];
    void f44b490() __asm__("__ZN6G2dRecC1Ev");
    E4Cn() { f44b490(); }
    ~E4Cn() __asm__("__ZN6G2dRecD1Ev");
char lom_gap_0[20]; };
struct __attribute__((aligned(8))) E4Rec {
    char p00[0x20];
    char lom_gap_0[32]; int f20;
    char lom_gap_1[4]; char p24[0x120 - 0x24];
    char lom_gap_2[56]; int f120;
};
struct __attribute__((aligned(8))) E4Un {
    char p00[0x28];
    char lom_gap_0[40]; int f28;
    char lom_gap_1[4]; char p2c[0x48 - 0x2c];
    char lom_gap_2[28]; int f48;
    char lom_gap_3[4]; char p4c[0x5ac - 0x4c];
    char lom_gap_4[832]; signed char f5ac;
};
struct __attribute__((aligned(8))) E4Cp {
    int w[19];
char lom_gap_0[44]; };
struct __attribute__((aligned(8))) E4Sq {
    char p00[0x4c];
    char lom_gap_0[76]; int cnt;
    int f415430() __asm__("__ZN5ArmyH20army_count_championsEv");
    int f4154a0() __asm__("__ZN5ArmyH16army_count_boatsEv");
    void f4e7ea0() __asm__("__ZN4G9Pg7f4e7ea0Ev");
};
extern E4Sq combat_attacker_army, combat_defender_army;
struct E4Ob {
    virtual void v0(int);
};
struct __attribute__((aligned(8))) E4Ob2 {
    char p00[8];
    char lom_gap_0[8]; int f8;
    char lom_gap_1[4]; char pc[0x10 - 0xc];
    char lom_gap_2[4]; int f10;
    char lom_gap_3[4]; int a14[6];
    char lom_gap_4[24]; int a2c[6];
    char lom_gap_5[24]; int f44;
};
extern "C" E4Ob2 *__cdecl f44b4f0(int k) __asm__("__Z14rec_new_44b4f0i");
struct E4Gl {
    E4Un *f4fbe60(E4Un *prev, int k) __asm__("__ZN5G10Fl26entity_table_next_of_classEP5G10Fei");
};
extern E4Gl map_entity_table;
struct E4Cb {
    E4Un *f44c0c0(int a, int *out) __asm__("__lom_abi_b4127da079");
};
extern E4Cb g_5aa12c;
struct E4Mv {
    int f00;
    char lom_gap_f[4]; int f04;
    char lom_gap_0[4]; char p08[0x14 - 8];
    E4Ob2 *f14;
    char p18[0x20 - 0x18];
    char lom_gap_1[8]; int f20;
    char lom_gap_2[4]; unsigned f24;
    char lom_gap_3[4]; char p28[0x48 - 0x28];
    char lom_gap_4[8]; int f48;
    E4Rec *f521e00() __asm__("__ZN5G11Id20unit_type_get_recordEv");
    int unit_change_type(int to) __asm__("__ZN4E4Mv16unit_change_typeEPS_");
};
int E4Mv::unit_change_type(int to)
{LOM_UNSHIFTED("src/eng/5274b0_unit_change_type.cpp: view unknown step: T:ArmyA@src/eng/415430_army_count_champions.cpp + 0x0 as T:E4Cp@src/eng/5274b0_unit_change_type.cpp");
    int old = f00;
    E4Rec *r1, *r2;
    f24 |= 8;
    f48 = -1;
    if (to != old) {
        r1 = f521e00();
        if (r1 == 0)
            return 0;
        f00 = to;
        r2 = f521e00();
        if (r2 == 0) {
            f00 = old;
            return 0;
        }
        if (r2->f20 != r1->f20 || r2->f120 != r1->f120) {
            E4Cn cn;
            int v10, v8, tmp;
            if (f14 == 0) {
                v10 = -1;
                v8 = 0;
            } else {
#ifdef __LP64__
                v10 = lom_cld(8, &(f14->f10));
                v8 = lom_cld(8, &(f14->f8));
#else
                v10 = *(int *)((char *)f14 + 0x10);
                v8 = *(int *)((char *)f14 + 8);
#endif
            }
            if (1 < r1->f120 && g_5a8078[local_player_record_index * 0x100] == 3) {
                E4Un *u = g_5aa12c.f44c0c0(f20, &tmp);
                E4Sq *sq;
                if (u == 0) {
                fail:
                    f00 = old;
                    return 0;
                }
                if (u->f48 == combat_attacker_player)
                    sq = &combat_attacker_army;
                else if (u->f48 != combat_defender_player)
                    goto fail;
                else
                    sq = &combat_defender_army;
                if (u->f5ac < 0 || sq->cnt <= u->f5ac)
                    goto fail;
                E4Un *w = map_entity_table.f4fbe60(0, 0);
                if (w != 0) {
                    do {
                        if (w != u && w->f48 == u->f48 && w->f5ac == u->f5ac)
                            break;
                        w = map_entity_table.f4fbe60(w, 0);
                    } while (w != 0);
                    if (w != 0) {
                        int a = sq->f4154a0();
                        int b = sq->f415430();
                        int c = sq->cnt;
                        if (8 < c - a - b || 0xe < c) {
                            f00 = old;
                            return 0;
                        }
                        *(E4Cp *)(USLOT(sq, c)) = *(E4Cp *)this;
                        u->f5ac = *((char *)sq + (152));
                        sq->cnt++;
                        f20 += u->f28 + 100000;
                        f24 |= 0x100;
                    }
                }
            }
            if (r2->f20 < 0) {
                if (1 < r2->f120 && g_5a8078[local_player_record_index * 0x100] != 3 && f14 != 0) {
                    ((E4Ob *)f14)->v0(1);
                    E4Ob2 *n = f44b4f0(3);
                    f14 = n;
                    n->f44 = 1;
                    int i = 0;
                    do {
                        lom_cst(lom_cnw(lom_cn0, 17, (char *)&(n->a14[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(i) * 4) - 40) / 4)]) - (char *)(n->a14) + 40), &(n->a14[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 20 + lom_ix(i) * 4) - 40) / 4)]),  (f04));
                        lom_cst(lom_cnw(lom_cn0, 17, (char *)&(n->a2c[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 44 + lom_ix(i) * 4) - 88) / 4)]) - (char *)(n->a2c) + 88), &(n->a2c[((lom_cm(lom_offmap19_v, lom_offmap19_s, 19, 44 + lom_ix(i) * 4) - 88) / 4)]),  (0));
                        i++;
                    } while (i < n->f44);
                }
            } else if (f14 != 0) {
                ((E4Ob *)f14)->v0(1);
                E4Ob2 *n = f44b4f0(r2->f20);
                f14 = n;
                if (n != 0) {
                    lom_cst(8, &(n->f10),  (v10));
                    lom_cst(8, &(f14->f8),  (v8));
                }
                if (g_5a8078[local_player_record_index * 0x100] == 3) {
                    combat_attacker_army.f4e7ea0();
                    combat_defender_army.f4e7ea0();
                }
            }
        }
    }
    return 1;
}
