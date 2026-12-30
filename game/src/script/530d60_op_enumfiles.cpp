#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a4.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enumfiles(GameScript *vm)
{
    ScriptValue p = vm->pop_inline();
    ScriptValue b = vm->pop_inline();
    char *s2;
    int err = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    if (err != 0) {
        s2 = 0;
    } else if ((char)b.tag != 8) {
        vm->throw_error(0xe);
        s2 = 0;
    } else {
        s2 = b.s;
    }
    ScriptValue c = vm->pop_inline();
    char *s3;
    vm->error_code = 0;
    vm->error_aux = 0;
    if ((char)c.tag != 8) {
        vm->throw_error(0xe);
        s3 = 0;
    } else {
        s3 = c.s;
    }
    if (s2 && s3)
        ((B530ae0 *)enum_files_list)->f530ae0(s3, s2, p.tag, LOM_SVV(p), vm);
}
