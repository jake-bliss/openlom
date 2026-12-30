#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b4.h"
#include "../../include/lom/lp64.h"
static inline char *ccm_str(GameScript *vm, ScriptValue v)
{
    if ((char)v.tag != 8) {
        vm->throw_error(0xe);
        return 0;
    }
    return LOM_SVS(char *, v);
}
void __cdecl op_changecombatmap(GameScript *vm)
{
    char *map;
    ScriptValue a = vm->pop_inline();
    if (W2c1ClrErr(vm))
        map = 0;
    else
        map = ccm_str(vm, a);
    ScriptValue b = vm->pop_inline();
    W2c1ClrErr(vm);
    char *scen = ccm_str(vm, b);
    if (map != 0)
        ((W4b4MapLoad *)g_5ae958)->f4a4be0(map);
    if (scen != 0) {
        ((W4b4State *)g_5aa12c)->f4eede0(scen);
        ((W4b4State *)g_5aa12c)->f4604f0();
    }
}
