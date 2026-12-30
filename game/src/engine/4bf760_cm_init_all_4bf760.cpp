#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/lp64.h"
struct CmPr {
    int a;
    lom_iptr b;
};
void G8Cm::f4bf760(int p)
{
    CmPr loc;
    if (f4bf800((int *)&loc, 2) == 0)
        return;
    int i = 0;
    a8 = p;
    ac = p;
    a24 = 0;
    a14 = 0;
    a18 = 0;
    a1c = -1;
    a20 = -1;
    G8Tn *t;
    if (p >= 0 && p < 16)
        t = (G8Tn *)&((G8Pl *)&player_table)[p];
    else
        t = 0;
    do {
        if (i != p) {
            a10 = i;
            a28 = t->player_get_contact_count(i);
            (*(G8Vm **)&game_script_vm)->f4d05e0(loc.a, LOM_SVSTORED(loc.b));
        }
        i++;
    } while (i < 16);
}
