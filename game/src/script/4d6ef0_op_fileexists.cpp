#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p4.h"
#include "lom_enhanced_game.h"
#ifdef __LP64__
extern int g_584ca0;
#endif
void __cdecl op_fileexists(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    char *s;
    int err = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    if (err != 0) {
        s = 0;
    } else if ((char)a.tag != 8) {
        vm->throw_error(0xe);
        s = 0;
    } else {
        s = a.s;
    }
    int ok = 0;
    int fix = s != 0 ? lom_fix_query(s) : -1;
#ifdef __LP64__
    if (s != 0 && __builtin_strcmp(s, "openlom:armed") == 0)
        fix = g_584ca0 != 0;
#endif
    if (fix >= 0)
        ok = fix;
    else if (s != 0) {
        void *f = W4a4_539610(s, str_fopen_rb);
        if (f != 0) {
            ok = 1;
            eng_free(f);
        }
    }
    VM_PUSH_LOCALVAL(vm, 1, ok ? -1 : 0);
}
