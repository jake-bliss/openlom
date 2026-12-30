#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c2.h"
#include "../../include/lom/lp64.h"
struct W4c2Fr {
    int Y; int  X;
    W4c2Ct arr[100];
    int n;
    ScriptValue c; ScriptValue  a; ScriptValue  b;
    int o2;
};
void __cdecl op_container(GameScript *vm)
{
    GameScript *g = vm;
    int o1;
    float fl;
    int a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10;
    float b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, b10;
    W4c2Fr F;
    ScriptValue v = g->pop();
    if (!script_value_decode(&v, &F.n, &o1, &fl)) {
        g->raise_error(0xe);
        return;
    }
    if (F.n < 1 || F.n > 100) {
        g->set_error_message(g_55793c);
        return;
    }
    int i = F.n - 1;
    W4c2Ct *p = &F.arr[i];
    for (; i >= 0; i--, p--) {
        ScriptValue t0 = g->pop();
        if (!script_value_decode(&t0, &p->f[9], &a0, &b0)) {
            g->raise_error(0xe);
            return;
        }
        ScriptValue t1 = g->pop();
        if (!script_value_decode(&t1, &p->f[8], &a1, &b1)) {
            g->raise_error(0xe);
            return;
        }
        ScriptValue t2 = g->pop();
        if (!script_value_decode(&t2, &p->f[7], &a2, &b2)) {
            g->raise_error(0xe);
            return;
        }
        ScriptValue t3 = g->pop();
        if (!script_value_decode(&t3, &p->f[6], &a3, &b3)) {
            g->raise_error(0xe);
            return;
        }
        ScriptValue t4 = g->pop();
        if (!script_value_decode(&t4, &p->f[10], &a4, &b4)) {
            g->raise_error(0xe);
            return;
        }
        ScriptValue t5 = g->pop();
        if (!script_value_decode(&t5, &p->f[5], &a5, &b5)) {
            g->raise_error(0xe);
            return;
        }
        ScriptValue t6 = g->pop();
        if (!script_value_decode(&t6, &p->f[4], &a6, &b6)) {
            g->raise_error(0xe);
            return;
        }
        ScriptValue t7 = g->pop();
        if (!script_value_decode(&t7, &p->f[3], &a7, &b7)) {
            g->raise_error(0xe);
            return;
        }
        ScriptValue t8 = g->pop();
        if (!script_value_decode(&t8, &p->f[2], &a8, &b8)) {
            g->raise_error(0xe);
            return;
        }
        ScriptValue t9 = g->pop();
        if (!script_value_decode(&t9, &p->f[1], &a9, &b9)) {
            g->raise_error(0xe);
            return;
        }
        ScriptValue t10 = g->pop();
        if (!script_value_decode(&t10, &p->f[0], &a10, &b10)) {
            g->raise_error(0xe);
            return;
        }
        p->f[11] = -1;
    }
    ScriptValue w = g->pop();
    if (!script_value_decode(&w, &F.o2, &o1, &fl)) {
        g->raise_error(0xe);
        return;
    }
    F.a = ((W4c2VM *)g)->pop_raise_inline();
    F.b = ((W4c2VM *)g)->pop_raise_inline();
    F.c = g->pop();
    if (g->pop_int(&F.X) && g->pop_int(&F.Y))
        g->push(1, LOM_SVN(((W4c2Gc *)imp_table)->graphic_new_container(&F.Y)));
}
