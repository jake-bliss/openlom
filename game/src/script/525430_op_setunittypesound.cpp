#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c6.h"
struct G12Rec {
    int f525190(int v);
    int f5251c0(int v);
    int f5251f0(int v);
};
void __cdecl op_setunittypesound(GameScript *vm)
{
    GameScript *g = vm;
    int x0, x1, x2;
    {
        int f;
        float fl;
        ScriptValue v;
        if (g->sp < g->stack_limit) {
            ScriptValue *s = g->stack;
            int n = g->sp + 1;
            g->sp = n;
            v = s[n - 1];
        } else {
            g->raise_error(6);
            ScriptValue t;
            t.tag = 0;
            v = t;
        }
        if (!script_value_decode(&v, &x0, &f, &fl)) {
            g->throw_error(0xe);
            return;
        }
    }
    {
        int f;
        float fl;
        ScriptValue v;
        if (g->sp < g->stack_limit) {
            ScriptValue *s = g->stack;
            int n = g->sp + 1;
            g->sp = n;
            v = s[n - 1];
        } else {
            g->raise_error(6);
            ScriptValue t;
            t.tag = 0;
            v = t;
        }
        if (!script_value_decode(&v, &x1, (int *)&fl, (float *)&f)) {
            g->throw_error(0xe);
            return;
        }
    }
    {
        int f;
        float fl;
        ScriptValue v;
        if (g->sp < g->stack_limit) {
            ScriptValue *s = g->stack;
            int n = g->sp + 1;
            g->sp = n;
            v = s[n - 1];
        } else {
            g->raise_error(6);
            ScriptValue t;
            t.tag = 0;
            v = t;
        }
        if (!script_value_decode(&v, &x2, (int *)&fl, (float *)&f)) {
            g->throw_error(0xe);
            return;
        }
    }
    char *rec;
    if (x2 >= 0 && x2 < g_5cd2f0 && g_5cd2f4 != 0)
        rec = g_5cd2f4 + ((lom_ix(x2 * 1000) - 0) / 1000 * 1104 + 0);
    else
        rec = 0;
    if (rec == 0) {
        g->set_error_message(g_5741a4);
        return;
    }
    if (x1 == 0x17) {
        if (!((G12Rec *)rec)->f525190(x0))
            g->set_error_message(msg_set_unit_type_sound_failed);
        return;
    }
    if (x1 == 0x18) {
        if (!((G12Rec *)rec)->f5251c0(x0))
            g->set_error_message(msg_set_unit_type_sound_failed);
        return;
    }
    if (x1 == 0x19) {
        if (!((G12Rec *)rec)->f5251f0(x0))
            g->set_error_message(msg_set_unit_type_sound_failed);
        return;
    }
    if (x1 >= 0 && x1 < 0x1a) {
        *(int *)(rec + x1 * 4 + (756)) = (LOM_UNSHIFTED("src/vm/525430_op_setunittypesound.cpp:96: st: integer of unknown width: some slots here are pointers"), x0);
        return;
    }
    g->set_error_message(msg_set_unit_type_sound_failed);
}
