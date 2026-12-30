#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p2.h"
#ifdef __LP64__
static void *lom_wait_cursor[3];
#endif
void __cdecl op_setwindowswaitcursorstate(GameScript *vm)
{
    int on;
    {
        ScriptValue v = vm->pop_inline();
        if (!vmc_dec_int(&v, &on)) {
            vm->throw_error(0xe);
            return;
        }
    }
    if (on != 0) {
        if (g_58327c == 0) {
#ifdef __LP64__
            ((W4a2B474a60 *)g_5a9e04)->cursor_save_state(lom_wait_cursor);
            g_58327c = 1;
#else
            char buf[12];
            W4a2WC *p = ((W4a2B474a60 *)g_5a9e04)->cursor_save_state(buf);
            g_583270.a = p->a;
            g_583270.b = p->b;
            int c = p->c;
            g_58327c = 1;
            g_583270.c = c;
#endif
        }
        ((W4a2B474a60 *)g_5a9e04)->cursor_show_wait();
        return;
    }
    if (g_58327c != 0) {
#ifdef __LP64__
        ((W4a2B474a60 *)g_5a9e04)->cursor_restore_state(lom_wait_cursor);
#else
        ((W4a2B474a60 *)g_5a9e04)->cursor_restore_state(&g_583270);
#endif
        g_58327c = 0;
    }
}
