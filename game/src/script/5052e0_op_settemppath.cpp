#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/script/ops_f.h"
void __cdecl op_settemppath(GameScript *vm)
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
        strcpy(temp_path, src);
        int n = strlen(temp_path);
        if (n > 0) {
            char c = temp_path[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6102928 + lom_ix(n - 1)) - 6162912)];
            if (c != '\\' && c != '/')
                strcat(temp_path, str_backslash);
        }
    }
}
