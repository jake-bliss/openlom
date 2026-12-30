#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_d.h"
void __cdecl op_setterrainspritelocation(GameScript *vm)
{
    int a, b, f;
    float g;
    {
        ScriptValue v = vm->pop_inline();
        if (!vmc_dec_int(&v, &a)) {
            vm->raise_error(0xe);
            return;
        }
    }
    {
        ScriptValue v = vm->pop_inline();
        if (!script_value_decode(&v, &b, &f, &g)) {
            vm->throw_error(0xe);
            return;
        }
    }
    Entity *e = g_state.find(b, 1);
    if (!e) {
        vm->set_error_message(msg_no_terrain_sprite);
        return;
    }
    ((OhdMap *)&g_state.map)->f4a6dd0(e, e->location, a);
}
