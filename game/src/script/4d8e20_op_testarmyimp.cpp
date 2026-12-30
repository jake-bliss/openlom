#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b3.h"
void __cdecl op_testarmyimp(GameScript *vm)
{
    GameScript *g = vm;
    EngUnit *un;
    int x, y, fx;
    float f;
    ScriptValue v = vm_pop_raise(g);
    if (script_value_decode(&v, &x, &fx, &f)) {
        v = vm_pop_raise(g);
        if (script_value_decode(&v, &y, &fx, &f)) {
            if (fetch_unit(g, (EngUnit **)&un)) {
                ((W4b3Army *)un)->f4f5b70(y);
                ((W4b3Imp *)((char *)(un) + (2224)))->mount_sprites_set_facing(y);
                if (W4B3_FLD(un, 2320) != 0)
                    W4B3_FLD(un, 2320)->imp_player_set_heading(y);
                if (W4B3_FLD(un, 2336) != 0)
                    W4B3_FLD(un, 2336)->imp_player_set_heading(y);
                ((W4b3Army *)un)->v30(x, 1);
                int t = ((W4b3Army *)un)->f47d680(x);
                ((W4b3Imp *)((char *)(un) + (2224)))->mount_sprites_set_action(t);
                ((W4b3Army *)un)->f411b50(x);
            }
            return;
        }
    }
    g->throw_error(0xe);
}
