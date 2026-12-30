#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c4.h"
extern char g_55c598[];
void __cdecl op_drawobject(GameScript *vm)
{
    int xx;
    ScriptValue v;
    int a, b, c;
    float f1, f2;
    W4C4_POP_R(vm, v);
    if (script_value_decode(&v, &a, (int *)&f1, &f2)) {
        W4C4_POP_R(vm, v);
        if (script_value_decode(&v, &b, (int *)&f2, &f1)) {
            W4C4_POP_T(vm, v);
            if (script_value_decode(&v, &c, (int *)&f2, &f1)) {
                W4C4_POP_T(vm, v);
                if (script_value_decode(&v, &xx, (int *)&f2, &f1)) {
                    *(volatile int *)&xx;
                    *(volatile int *)&xx;
                    *(volatile int *)&xx;

                    int *pg = (int *)((B491ec0 *)imp_table)->graphic_get_page(xx);
                    if (pg == 0) {
                        vm->set_error_message(msg_no_page);
                        return;
                    }
                    W4c4Ob *o = (W4c4Ob *)((W4c4B491c20 *)imp_table)->graphic_slot_at(c);
                    if (o == 0) {
                        vm->set_error_message(g_55c598);
                        return;
                    }
                    if (o->graphic_draw(pg, b, a, -1, 1) == 0)
                        vm->set_error_message(g_572614);
                    return;
                }
            }
        }
    }
    vm->throw_error(0xe);
}
