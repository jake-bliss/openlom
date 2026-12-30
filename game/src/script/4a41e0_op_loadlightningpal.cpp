#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a3.h"
#include "../../include/lom/lp64.h"
void __cdecl op_loadlightningpal(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    char *s;
    if (W2c1ClrErr(vm)) {
        s = 0;
    } else if ((v.tag & 0xff) == 8) {
        s = LOM_SVS(char *, v);
    } else {
        vm->throw_error(0xe);
        s = 0;
    }
    int r = ((B4a4100 *)g_584ca8)->lightning_load_palette(s);
    VM_PUSH_LOCALVAL(vm, 1, r);
}
