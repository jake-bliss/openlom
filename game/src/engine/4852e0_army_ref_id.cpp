#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern char combat_attacker_army[];
extern char combat_defender_army[];
extern char g_5ab344[];
extern char g_5ab920[];
extern char g_5abefc[];
extern char g_5ac4d8[];
extern char g_5acab4[];
extern char g_5ad090[];
extern char g_5ad66c[];
extern char g_5adc50[];
extern char g_5ae22c[];
extern char g_5ae950[];
int __stdcall army_ref_id(int *p)
{LOM_UNSHIFTED("src/vm/52a090_op_getunitlevelrange.cpp: view unknown step: A:__Z11army_ref_idPi:0 + 0x0 as T:Slot4c#fee65608");
    if (p == 0)
        return -1;
    if (p == *(int **)&g_5ae950)
        return -3;
    if (p == (int *)&combat_attacker_army)
        return -4;
    if (p == (int *)&combat_defender_army)
        return -5;
    if (p == (int *)&g_5ab344)
        return -6;
    if (p == (int *)&g_5ab920)
        return -7;
    if (p == (int *)&g_5abefc)
        return -8;
    if (p == (int *)&g_5ac4d8)
        return -9;
    if (p == (int *)&g_5acab4)
        return -10;
    if (p == (int *)&g_5ad090)
        return -11;
    if (p == (int *)&g_5ad66c)
        return -12;
    if (p == (int *)&g_5adc50)
        return -13;
    if (p == (int *)&g_5ae22c)
        return -14;
    return p[(20)];
}
