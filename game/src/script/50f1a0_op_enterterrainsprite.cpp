#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_d.h"
void __cdecl op_enterterrainsprite(GameScript *vm)
{LOM_UNSHIFTED("src/vm/50f1a0_op_enterterrainsprite.cpp: view parted flow: V:__Z21op_enterterrainspriteP10GameScript:e:53707@src/vm/50f1a0_op_enterterrainsprite.cpp + 0x0 as A:__ZN4Self16bldg_link_43d490EP6Entity:t");
    ScriptValue v = vm->pop_inline();
    int x;
    if (!vmc_dec_int(&v, &x)) {
        vm->throw_error(0xe);
        return;
    }
    EngUnit *u;
    if (fetch_unit(vm, &u)) {
        Entity *e = g_state.find(x, 1);
        if (!e)
            vm->set_error_message(msg_no_terrain_sprite);
        else
            ((OhdBE *)u)->f4225a0(e, 0);
    }
}
