#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b2.h"
#include "../../include/lom/engplayer.h"
void __cdecl op_setplayerindicatoraura(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int a, b;
    if (!vmc_dec_int_v(v, &a)) {
        vm->throw_error(0xe);
        return;
    }
    v = vm->pop_inline();
    if (!vmc_dec_int_v(v, &b)) {
        vm->throw_error(0xe);
        return;
    }
    EngPlayer *p;
    if (fetch_player(vm, &p)) {
        ((W4b2Aura *)p)->fx_set_init(b, a, -1);
        ((W4b2Aura *)p)->fx_set_set_action(3);
    }
}
