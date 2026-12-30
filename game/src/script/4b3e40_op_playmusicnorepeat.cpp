#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p1.h"
void __cdecl op_playmusicnorepeat(GameScript *vm)
{
    unsigned tag;
    char *ps;
    ScriptValue v;
    if (vm->sp < vm->stack_limit) {
        ScriptValue *st = vm->stack;
        int n = vm->sp + 1;
        vm->sp = n;
        tag = lom_cld(8, &(st[n - 1].tag));
        ps = st[n - 1].s;
    } else {
        vm->throw_error(6);
        tag = 0;
        ps = v.s;
    }
    int e = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    char *s;
    if (e == 0) {
        if ((char)tag != 8) {
            vm->throw_error(0xe);
            s = 0;
        } else
            s = ps;
    } else {
        s = 0;
    }
    if (lom_cld(8, &(snd_directsound))) {
        ((W4a1B4b32c0 *)music_stream)->snd_stream_close();
        g_5863e4 = 2;
        ((W4a1B4b32c0 *)music_stream)->snd_stream_start_file(s, 0);
    }
}
