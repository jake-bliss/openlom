#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/game/script/ops_w2d_p2.h"
#define PUSHR(vm, T, P) \
    do { \
        ScriptValue _v; \
        _v.tag = (T); \
        _v.i = (P); \
        int _n = (vm)->sp; \
        if (_n != 0) { \
            _n--; \
            (vm)->sp = _n; \
            (vm)->stack[_n] = _v; \
        } else { \
            (vm)->raise_error(3); \
        } \
    } while (0)
void __cdecl op_getxywhdata(GameScript *vm)
{
    float fc, f10;
    int a;
    ScriptValue v = ((W2c1VM *)vm)->pop_raise_inline();
    if (!script_value_decode(&v, &a, (int *)&f10, &fc)) {
        vm->raise_error(0xe);
        return;
    }
    int *p = ((B492910_d2 *)imp_table)->graphic_get_xywh(a);
    if (!p) {
        vm->set_error_message(g_57289c);
        PUSHR(vm, 1, 0);
        PUSHR(vm, 1, 0);
        PUSHR(vm, 1, 0);
        PUSHR(vm, 1, 0);
    }
    PUSHR(vm, 1, p[0]);
    PUSHR(vm, 1, p[1]);
    ScriptValue t, u;
    t.tag = 1;
    t.i = p[2];
    vm->push_value(t);
    u.tag = 1;
    u.i = p[3];
    vm->push_value(u);
}
