#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enumcitiesinbarter(GameScript *vm)
{
    ScriptValue p = vm->pop_inline();
    if ((char)p.tag == 0)
        return;
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int(&v, &id)) {
        vm->throw_error(0xe);
        return;
    }
    ((B435c70 *)g_584cd4)->barter_enum_cities(vm, id, p.tag, LOM_SVV(p));
}
