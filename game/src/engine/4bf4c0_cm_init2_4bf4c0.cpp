#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/save_load.h"
#include "../../include/lom/lp64.h"
struct CmPr {
    int a;
    lom_iptr b;
};
extern char game_script_vm[];
struct __attribute__((aligned(8))) E2Pe {
    char p[0x1d84];
char lom_gap_0[828]; };
extern E2Pe player_table[16];
struct E2Cx {
    int a0, a4, a8, ac;
    int barter_side_market_value(int a, int b) __asm__("__ZN9G2aBarter24barter_side_market_valueEii");
};
struct __attribute__((aligned(8))) E2Cm {
    int a0; char lom_gap_0[4]; int  a4; char lom_gap_1[4]; int  a8; int  ac; int  a10; int  a14; int  a18; int  a1c; int  a20; int  a24; int  a28;
    int f4bf800(int *out, int k) __asm__("__ZN4G8Cm7f4bf800EPii");
    void cm_init2_4bf4c0(int p, E2Cx *x);
};
void E2Cm::cm_init2_4bf4c0(int p, E2Cx *x)
{
    a8 = p;
    int c = x->a8;
    ac = c;
    int d = x->ac;
    a10 = d;
    int w = p;
    if (p != c && p != d) {
        char *base = (p < 0 || p >= 16) ? 0 : (char *)&player_table[p];
        char *r1 = (c < 0 || c >= 16) ? 0 : base + ( 3440 ) + c * LOM_HSTRIDE;
        char *r2 = (d < 0 || d >= 16) ? 0 : base + ( 3440 ) + d * LOM_HSTRIDE;
        w = c;
        if (*(int *)(r1 + 0xc) <= *(int *)(r2 + 0xc))
            w = d;
    }
    a14 = x->barter_side_market_value(w, 1);
    a18 = x->barter_side_market_value(w, 0);
    if (a14 > a18) {
        a1c = a10;
        a20 = ac;
    } else if (a14 < a18) {
        a1c = ac;
        a20 = a10;
    } else {
        a1c = -1;
        a20 = -1;
    }
    E2Tn *t = (p < 0 || p >= 16) ? 0 : (E2Tn *)&player_table[p];
    if (ac == p)
        t->player_inc_contact_count(a10);
    else if (a10 == p)
        t->player_inc_contact_count(ac);
    a24 = t->player_get_contact_count(ac);
    a28 = t->player_get_contact_count(a10);
    CmPr loc;
    if (f4bf800((int *)&loc, 0))
        (*(E2Vm **)&game_script_vm)->f4d05e0(loc.a, (int *)loc.b);
}
