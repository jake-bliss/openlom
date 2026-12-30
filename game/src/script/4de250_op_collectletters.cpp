#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d_p3.h"
#ifdef __LP64__
void __cdecl op_collectletters(GameScript *vm)
{
    ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
    char *s;
    if (W2c1ClrErr(vm)) {
        s = 0;
    } else if ((v.tag & 0xff) != 8) {
        vm->throw_error(0xe);
        s = 0;
    } else {
        s = v.s;
    }
    if (s) {
        int a, b, c;
        {
            int i;
            float f;
            ScriptValue w = ((W2c1VM *)vm)->pop_raise_inline();
            if (!script_value_decode(&w, &c, &i, &f)) {
                vm->throw_error(0xe);
                return;
            }
        }
        {
            int i;
            float f;
            ScriptValue w = ((W2c1VM *)vm)->pop_raise_inline();
            if (!script_value_decode(&w, &b, &i, &f)) {
                vm->throw_error(0xe);
                return;
            }
        }
        {
            int i;
            float f;
            ScriptValue w = ((W2c1VM *)vm)->pop_raise_inline();
            if (!script_value_decode(&w, &a, &i, &f)) {
                vm->throw_error(0xe);
                return;
            }
        }
        if (!((B4932d0 *)imp_table)->graphic_font_collect_letters(a, b, c, s))
            vm->set_error_message(g_5728a4);
    }
}
#else
void __cdecl op_collectletters(GameScript *vm)
{
    ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
    int s;
    if (W2c1ClrErr(vm)) {
        s = 0;
    } else if ((v.tag & 0xff) != 8) {
        vm->throw_error(0xe);
        s = 0;
    } else {
        s = v.i;
    }
    if (s) {
        int a, b, c;
        {
            int i;
            float f;
            ScriptValue w = ((W2c1VM *)vm)->pop_raise_inline();
            if (!script_value_decode(&w, &c, &i, &f)) {
                vm->throw_error(0xe);
                return;
            }
        }
        {
            int i;
            float f;
            ScriptValue w = ((W2c1VM *)vm)->pop_raise_inline();
            if (!script_value_decode(&w, &b, &i, &f)) {
                vm->throw_error(0xe);
                return;
            }
        }
        {
            int i;
            float f;
            ScriptValue w = ((W2c1VM *)vm)->pop_raise_inline();
            if (!script_value_decode(&w, &a, &i, &f)) {
                vm->throw_error(0xe);
                return;
            }
        }
        if (!((B4932d0 *)imp_table)->graphic_font_collect_letters(a, b, c, s))
            vm->set_error_message(g_5728a4);
    }
}
#endif
