#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/engplayer.h"
void __cdecl op_controlsfaith(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int(&v, &id)) {
        vm->throw_error(0xe);
        return;
    }
    EngPlayer *p;
    if (!fetch_player(vm, &p))
        return;
    int r = ((B4c0110 *)p)->player_controls_faith(id) != 0 ? -1 : 0;
    VM_PUSH_LOCALVAL(vm, 1, r);
}
