#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_d.h"
void __cdecl op_longmovetosprite(GameScript *vm)
{
    int id, a;
    {
        ScriptValue v = vm->pop_inline();
        if (!vmc_dec_int_tp(v.tag, v.i, &id)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue v = vm->pop_inline();
        if (!vmc_dec_int_tp(v.tag, v.i, &a)) {
            vm->throw_error(0xe);
            return;
        }
    }
    EngUnit *u;
    if (!fetch_unit(vm, &u)) return;
    Entity *e = ((OhdTab *)&map_entity_table)->f4f6000(id);
    if (!e) {
        vm->set_error_message(g_573e94);
        return;
    }
    ((OhdUnit2 *)u)->f420b80(e->location, 0x40, a, id, -1, 0);
}
