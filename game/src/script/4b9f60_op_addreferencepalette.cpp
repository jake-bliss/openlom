#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/lp64.h"
void __cdecl op_addreferencepalette(GameScript *vm)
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
    if (s) {
        int r = ((B4b9e20 *)g_5cd34c)->sprite_ref_palette_add(s);
        VM_PUSH_LOCALVAL(vm, 1, r);
    } else {
        VM_PUSH_LOCALVAL(vm, 1, -1);
    }
}
