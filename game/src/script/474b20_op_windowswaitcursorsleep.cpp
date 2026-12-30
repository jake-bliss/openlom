#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p2.h"
#include "../../include/lom/direct.h"
void __cdecl op_windowswaitcursorsleep(GameScript *vm)
{
#ifdef __LP64__
    void *buf[3];
#else
    char buf[12];
#endif
    int ms;
    ScriptValue v = vm->pop_inline();
    if (!vmc_dec_int(&v, &ms)) {
        vm->throw_error(0xe);
        return;
    }
    if (ms >= 0 && ms <= 0x7530) {
        ((W4a2B474a60 *)g_5a9e04)->cursor_save_state(buf);
        ((W4a2B474a60 *)g_5a9e04)->cursor_show_wait();
        Sleep(ms);
        ((W4a2B474a60 *)g_5a9e04)->cursor_restore_state(buf);
        return;
    }
    vm->set_error_message(g_5586a4);
}
