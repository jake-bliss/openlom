#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_g.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/nfield.h"
void __cdecl op_canaffordbuilding_getresourcesinfo(GameScript *vm)
{LOM_UNSHIFTED("src/vm/445390_op_canaffordbuilding_getresourcesinfo.cpp: view parted flow: V:__Z37op_canaffordbuilding_getresourcesinfoP10GameScript:city:58386@src/vm/445390_op_canaffordbuilding_getresourcesinfo.cpp + 0x0 as T:B13@src/eng/43e910_building_enum_possible.cpp");
    int r_d04 = 1, r_d08 = 1, r_gold = 1, r_cfc = 1, ok = 1;
    int a, adj, c, id;
    Entity *b;
    Player *pl;
    int *cost = 0;
    {
        ScriptValue s = vm->pop();
        int f; float g;
        if (!script_value_decode(&s, &a, &f, &g)) {
            vm->throw_error(0xe);
            vm->set_error_message(g_5567d8);
            goto out;
        }
    }
    {
        ScriptValue s = vm->pop();
        int f; float g;
        if (!script_value_decode(&s, &adj, &f, &g)) goto bad;
    }
    {
        ScriptValue s = vm->pop();
        int f; float g;
        if (!script_value_decode(&s, &c, &f, &g)) goto bad;
    }
    {
        ScriptValue s = vm->pop();
        int f; float g;
        if (!script_value_decode(&s, &id, &f, &g)) goto bad;
    }
    {
        Entity *city = g_state.find(id, 2);
        if (city != 0) {
            int o = LOM_LINKIDX(city->get_link());
            pl = (o >= 0 && o < 16) ? &g_state.players[o] : 0;
            b = ((EntC *)city)->f43e7b0();
            if (b == 0) {
                ok = 0;
                goto out;
            }
            if (adj < 0)
                adj = (*(int *)((char *)(void *)((lom_iptr)(b) | 0) + (200)));
            cost = (int *)g_5cd31c.f43d300(c, adj, a);
            if (cost == 0) {
                ok = 0;
                goto out;
            }
            if (b->get_link() != city->get_link()) {
                ok = 0;
                goto out;
            }
        } else if (id != -1) {
            Entity *sp = g_state.find(id, 1);
            int x;
            if (sp != 0 && ((OgSp *)sp)->f50f7b0(&x) != 0) {
                int k = map_entity_table.f452a50(x);
                if (k != -1) {
                    b = g_state.find(k, 3);
                    if (b != 0 && sp->get_link() == b->get_link()) {
                        int o = LOM_LINKIDX(b->get_link());
                        pl = (o >= 0 && o < 16) ? &g_state.players[o] : 0;
                        if (adj < 0)
                            adj = (*(short *)((char *)(void *)((lom_iptr)(b) | 0) + (290)));
                        cost = (int *)g_5cd31c.f43d300(c, adj, a);
                        if (cost == 0) {
                            ok = 0;
                            goto out;
                        }
                    }
                }
            }
        }
    }
    if (!cost) {
        ok = 0;
        goto out;
    }
    r_gold = cost[3] <= (*(int *)((char *)(void *)((lom_iptr)(b) | 0) + (328))) << 8;
    r_cfc = cost[4] <= OG_FLD(pl, 3392);
    r_d04 = cost[5] <= OG_FLD(pl, 3400);
    r_d08 = cost[6] <= OG_FLD(pl, 3404);
    goto out;
bad:
    vm->throw_error(0xe);
    vm->set_error_message(g_5567d8);
out:
    VM_PUSH_LOCALVAL(vm, 1, r_d04 ? -1 : 0);
    VM_PUSH_LOCALVAL(vm, 1, r_cfc ? -1 : 0);
    VM_PUSH_LOCALVAL(vm, 1, r_d08 ? -1 : 0);
    VM_PUSH_LOCALVAL(vm, 1, r_gold ? -1 : 0);
    VM_PUSH_LOCALVAL(vm, 1, ok ? -1 : 0);
}
