#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/script/machine.h"
#include "../../include/lom/uslot.h"
void __cdecl op_setchampionname(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    char *src;
    int err = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    if (err != 0) {
        src = 0;
    } else if ((char)a.tag != 8) {
        vm->throw_error(0xe);
        src = 0;
    } else {
        src = a.s;
    }
    if (src) {
        EngUnit *u;
        int idx;
        if (fetch_unit2(vm, &u, &idx)) {
            strncpy((char *)u + LOM_USLOTF(idx, 0xec), src, 0x1f);
            ((char *)u + LOM_USLOTF(idx, 0x10a))[0] = 0;
        }
    }
}
