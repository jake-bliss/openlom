#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a4.h"
void __cdecl op_playvideoshutdown(GameScript *vm)
{
    int xx;
    int b;
    float f;
    char *name;
    ScriptValue v = ((W3a4VM *)vm)->pop_raise_inline();
    if (!script_value_decode(&v, &xx, &b, &f))
        goto bad;
    ScriptValue s = ((W3a4VM *)vm)->pop_raise_inline();
    if (vmc_41da00(vm) != 0) {
        name = 0;
    } else if ((char)s.tag != 8) {
        vm->throw_error(0xe);
        name = 0;
    } else {
        name = s.s;
    }
    if (name == 0) {
        vm->set_error_message(msg_no_filename);
        return;
    }
    v = ((W3a4VM *)vm)->pop_raise_inline();
    if (!script_value_decode(&v, &video_pos_y, &b, &f))
        goto bad;
    v = ((W3a4VM *)vm)->pop_raise_inline();
    if (!script_value_decode(&v, &g_5869dc, &b, &f)) {
        vm->raise_error(0xe);
        return;
    }
    v = ((W3a4VM *)vm)->pop_raise_inline();
    if (!script_value_decode(&v, &g_5869f0, &b, &f)) {
        vm->raise_error(0xe);
        return;
    }
    *(volatile int *)&xx;
    *(volatile int *)&xx;
    *(volatile int *)&xx;

    if (!((B531120 *)smk_player)->f531120(name, xx))
        vm->set_error_message(msg_playvideo_failed);
    return;
bad:
    vm->throw_error(0xe);
}
