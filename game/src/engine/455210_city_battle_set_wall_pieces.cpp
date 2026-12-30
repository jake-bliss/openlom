#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G2rEnt {
    char p[0x10];
    char lom_gap_0[16]; unsigned fl;
};
struct G2rTab {
    G2rEnt *f4b0ee0(int id) __asm__("__ZN4G7Ar7f4b0ee0Ei");
};
extern G2rTab g_5cd304;
struct __attribute__((aligned(8))) G2rSl {
    int f0; char lom_gap_0[4]; int  f4; char lom_gap_1[4]; int  f8; char lom_gap_2[4]; int  fc; char lom_gap_3[4]; int  f10;
    void city_battle_set_wall_pieces(int a, int b, int c, int d, int e);
};
void G2rSl::city_battle_set_wall_pieces(int a, int b, int c, int d, int e)
{
    G2rEnt *p = g_5cd304.f4b0ee0(d);
    if (p)
        p->fl &= 0xffe3ffff;
    p = g_5cd304.f4b0ee0(e);
    if (p)
        p->fl &= 0xffe3ffff;
    lom_cst(8, &(f10),  (e));
    lom_cst(8, &(f0),  (a));
    lom_cst(8, &(f4),  (b));
    lom_cst(8, &(f8),  (c));
    lom_cst(8, &(fc),  (d));
}
