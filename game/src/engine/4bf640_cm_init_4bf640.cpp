#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/save_load.h"
#include "../../include/lom/types/city_unit.h"
#include "../../include/lom/types/bldg_unit.h"
#include "../../include/lom/lp64.h"
struct CmPr {
    int a;
    lom_iptr b;
};
extern char game_script_vm[];
extern int g_5ae8a0, combat_attacker_player, combat_defender_player, g_5ae898, g_5ae89c;
struct __attribute__((aligned(8))) E2Pe {
    char p[0x1d84];
char lom_gap_0[828]; };
extern E2Pe player_table[16];
struct __attribute__((aligned(8))) E2Cm {
    int a0; char lom_gap_0[4]; int  a4; char lom_gap_1[4]; int  a8; int  ac; int  a10; int  a14; int  a18; int  a1c; int  a20; int  a24; int  a28;
    int f4bf800(int *out, int k) __asm__("__ZN4G8Cm7f4bf800EPii");
    void cm_init_4bf640(int p);
};
void E2Cm::cm_init_4bf640(int p)
{
    CityUnit *b = g_state.find_city(g_5ae8a0, 3);
    BldgUnit *c = g_state.find_bldg(g_5ae8a0, 2);
    a8 = p;
    ac = combat_attacker_player;
    a10 = combat_defender_player;
    a14 = g_5ae898;
    a18 = g_5ae89c;
    if (b != 0)
        a18 += b->f451970();
    if (c != 0)
        a18 += c->f440e90();
    a1c = ((E2Pk *)&g_state)->f50b9a0();
    a20 = ((E2Pk *)&g_state)->f50b9d0();
    E2Tn *t = (p < 0 || p >= 16) ? 0 : (E2Tn *)&player_table[p];
    if (ac == p)
        t->player_inc_contact_count(a10);
    else if (a10 == p)
        t->player_inc_contact_count(ac);
    a24 = t->player_get_contact_count(ac);
    a28 = t->player_get_contact_count(a10);
    CmPr loc;
    if (f4bf800((int *)&loc, 1))
        (*(E2Vm **)&game_script_vm)->f4d05e0(loc.a, (int *)loc.b);
}
