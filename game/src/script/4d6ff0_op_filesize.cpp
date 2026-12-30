#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b3.h"
void __cdecl op_filesize(GameScript *vm)
{
    char *s;
    int n = 0;
    {
        ScriptValue v = vm->pop_inline();
        int e = vm->error_code;
        vm->error_code = 0;
        vm->error_aux = 0;
        if (e != 0) {
            s = 0;
        } else if ((char)v.tag != 8) {
            vm->throw_error(0xe);
            s = 0;
        } else {
            s = v.s;
        }
    }
    if (s != 0) {
        _iobuf *fp = fopen(s, str_fopen_rb);
        if (fp == 0) {
            vm->set_error_message(g_5725a4);
        } else {
#ifdef __LP64__
            n = ((int (__cdecl *)(int))script_crt_548e10)(((int (__cdecl *)(void *))script_crt_548ec0)(fp));
#else
            n = ((int (__cdecl *)(int))script_crt_548e10)(script_crt_548ec0((int)fp));
#endif
            fclose(fp);
        }
    }
    VM_PUSH_LOCALVAL(vm, 1, n);
}
