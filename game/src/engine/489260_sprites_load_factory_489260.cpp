#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders_script.h"
#include "../../include/lom/lp64.h"
extern VmQ *game_script_vm;
int TableB9::load_d(void *fp, unsigned a, lom_svpay b)
{LOM_UNSHIFTED("src/eng/489260_sprites_load_factory_489260.cpp: view parted flow: V:__ZN7TableB96load_dEPvj9lom_svpay:s~22:51513@src/eng/489260_sprites_load_factory_489260.cpp + 0x0 as A:__ZN4Sp6012tsprite_loadEPv:t");
    if (fp == 0)
        return 0;
    lom_cst(8, &(no_sort),  (1));
    int n;
    eng_fread(&n, 4, 1, fp);
    for (int i = 0; i < n; i++) {
        int cls;
        Entity *e;
        Sp60 *s = 0;
        eng_fread(&cls, 4, 1, fp);
        switch (cls) {
        case 0: e = (Entity *)new ArmyC; break;
        case 1: e = (Entity *)new Sp60; s = (Sp60 *)e; break;
        case 2: e = (Entity *)new BldgC; break;
        case 3: e = (Entity *)new City; break;
        case 4: e = (Entity *)new Cls4; break;
        case 7: e = f47cbd0(); break;
        case 8: e = (Entity *)new Cls8; break;
        case 9: e = (Entity *)new Cls9; break;
        default:
            g_584ae8.f5047d0("Unrecognized sprite type");
            lom_cst(8, &(no_sort),  (0));
            return 0;
        }
        if (e != 0 && s != 0) {
            e->table = this;
            s->tsprite_load(fp);
            VmQ *vm = game_script_vm;
            VM_PUSH_LOCALVAL(vm, 1, PF(s, int, 144));
            game_script_vm->f4d05e0(a, b);
            lom_delete(e);
        }
    }
    lom_cst(8, &(no_sort),  (0));
    return 1;
}
