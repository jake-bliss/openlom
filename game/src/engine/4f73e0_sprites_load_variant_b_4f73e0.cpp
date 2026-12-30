#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders_script.h"
#include "../../include/lom/lp64.h"
extern VmQ *game_script_vm;
int TableB9::load_c(void *fp, int append)
{
    if (fp == 0)
        return 0;
    if (append == 0)
        f4f5d20();
    int n;
    eng_fread(&n, 4, 1, fp);
    Entity *e = 0;
    for (int i = 0; i < n; i++) {
        int cls;
        eng_fread(&cls, 4, 1, fp);
        switch (cls) {
        case 0: e = (Entity *)new ArmyC; break;
        case 1: e = (Entity *)new Sp60; break;
        case 2: e = (Entity *)new BldgC; break;
        case 3: e = (Entity *)new City; break;
        case 4: e = (Entity *)new Cls4; break;
        case 7: e = f47cbd0(); break;
        case 8: e = (Entity *)new Cls8; break;
        case 9: e = (Entity *)new Cls9; break;
        default:
            g_584ae8.f5047d0("Unrecognized sprite type");
        }
        e->table = this;
        ((EntSlot10 *)e)->slot10(fp);
    }
    if (g_5787c8)
        game_script_vm->f4d05e0(*(int *)&g_5787c8, LOM_GPAY(g_5787cc));
    return 1;
}
