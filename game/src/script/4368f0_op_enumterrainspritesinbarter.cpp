#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enumterrainspritesinbarter(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    if ((a.tag & 0xff) != 0) {
        ScriptValue b = vm->pop_inline();
        int id;
        if (!vmc_dec_int(&b, &id)) {
            vm->throw_error(0xe);
            return;
        }
        ((B435dd0 *)g_584cd4)->barter_enum_terrain_sprites(vm, id, a.tag, LOM_SVV(a));
    }
}
