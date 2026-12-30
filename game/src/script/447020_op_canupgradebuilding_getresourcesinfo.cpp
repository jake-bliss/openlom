#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_g.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/nfield.h"
void __cdecl op_canupgradebuilding_getresourcesinfo(GameScript *vm)
{LOM_UNSHIFTED("src/vm/447020_op_canupgradebuilding_getresourcesinfo.cpp: view parted flow: V:__Z38op_canupgradebuilding_getresourcesinfoP10GameScript:c:57912@src/vm/447020_op_canupgradebuilding_getresourcesinfo.cpp + 0x0 as T:B13@src/eng/43e910_building_enum_possible.cpp");
    int fa = 0, fb = 0, fc = 0, fd = 0;
    char *p = 0;
    int *cost = 0;
    int id;
    {
        ScriptValue v = vm->pop();
        int f; float g;
        if (!script_value_decode(&v, &id, &f, &g)) {
            vm->throw_error(0xe);
            goto pushes;
        }
    }
    {
        Entity *c = g_state.find(id, 2);
        Entity *d = g_state.find(id, 3);
        if (c != 0) {
            int l = LOM_LINKIDX(c->get_link());
            p = (l >= 0 && l < 16) ? (char *)&g_players[l] : 0;
            if (p == 0) goto pushes;
            cost = (int *)g_5cd31c.f43d300(OG_FLD(c, 176), *(short *)((char *)c + ( 170 )), OG_FLD(c, 184) + 1);
            if (cost == 0) goto pushes;
            Entity *q = ((OgM *)c)->f43e7b0();
            if (q == 0) goto pushes;
            int e = (*(int *)((char *)(void *)((lom_iptr)(q) | 0) + (328)));
            fb = cost[3] <= ((e < 0 ? 0 : e) << 8);
        } else if (d != 0) {
            int l = LOM_LINKIDX(d->get_link());
            p = (l >= 0 && l < 16) ? (char *)&g_players[l] : 0;
            if (p == 0) goto pushes;
            cost = (int *)g_5cd31c.f43d300(0, (*(short *)((char *)(void *)((lom_iptr)(d) | 0) + (290))), (*(int *)((char *)(void *)((lom_iptr)(d) | 0) + (304))) + 1);
            if (cost == 0) goto pushes;
            int e = (*(int *)((char *)(void *)((lom_iptr)(d) | 0) + (328)));
            fb = cost[3] <= ((e < 0 ? 0 : e) << 8);
        } else {
            vm->set_error_message(g_556710);
        }
    }
    {
        int x = OG_FLD(p, 3400);
        fa = cost[5] <= ((x < 0 ? 0 : x >> 8) << 8);
        x = OG_FLD(p, 3392);
        fc = cost[4] <= ((x < 0 ? 0 : x >> 8) << 8);
        x = OG_FLD(p, 3404);
        fd = cost[6] <= ((x < 0 ? 0 : x >> 8) << 8);
    }
pushes:
    VM_PUSH_LOCALVAL(vm, 1, fa ? -1 : 0);
    VM_PUSH_LOCALVAL(vm, 1, fc ? -1 : 0);
    VM_PUSH_LOCALVAL(vm, 1, fd ? -1 : 0);
    VM_PUSH_LOCALVAL(vm, 1, fb ? -1 : 0);
}
