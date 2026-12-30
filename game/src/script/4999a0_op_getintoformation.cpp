#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a3.h"
void __cdecl op_getintoformation(GameScript *vm)
{
    float fc;
    int fx, a, b, c, d, xx;
    EngPlayerRec *p;
    {
    ScriptValue v;
    if (vm->sp < vm->stack_limit) {
        ScriptValue *s_ = vm->stack;
        int n_ = vm->sp + 1;
        vm->sp = n_;
        v = s_[n_ - 1];
    } else {
        vm->raise_error(6);
        ScriptValue t_;
        t_.tag = 0;
        v = t_;
    }
    if (!script_value_decode(&v, &xx, &fx, &fc)) {
        vm->raise_error(0xe);
        return;
    }
    }
    {
    ScriptValue v;
    if (vm->sp < vm->stack_limit) {
        ScriptValue *s_ = vm->stack;
        int n_ = vm->sp + 1;
        vm->sp = n_;
        v = s_[n_ - 1];
    } else {
        vm->raise_error(6);
        ScriptValue t_;
        t_.tag = 0;
        v = t_;
    }
    if (!script_value_decode(&v, &a, (int *)&fc, (float *)&fx)) {
        vm->raise_error(0xe);
        return;
    }
    }
    {
    ScriptValue v;
    if (vm->sp < vm->stack_limit) {
        ScriptValue *s_ = vm->stack;
        int n_ = vm->sp + 1;
        vm->sp = n_;
        v = s_[n_ - 1];
    } else {
        vm->raise_error(6);
        ScriptValue t_;
        t_.tag = 0;
        v = t_;
    }
    if (!script_value_decode(&v, &b, (int *)&fc, (float *)&fx)) {
        vm->raise_error(0xe);
        return;
    }
    }
    {
    ScriptValue v;
    if (vm->sp < vm->stack_limit) {
        ScriptValue *s_ = vm->stack;
        int n_ = vm->sp + 1;
        vm->sp = n_;
        v = s_[n_ - 1];
    } else {
        vm->raise_error(6);
        ScriptValue t_;
        t_.tag = 0;
        v = t_;
    }
    if (!script_value_decode(&v, &c, (int *)&fc, (float *)&fx)) {
        vm->raise_error(0xe);
        return;
    }
    }
    {
    ScriptValue v = vm->pop();
    if (!script_value_decode(&v, &d, (int *)&fc, (float *)&fx)) {
        vm->throw_error(0xe);
        return;
    }
    }
    if (g_5577c8 < 0 || g_5577c8 >= 16) {
        vm->set_error_message(msg_no_player);
        return;
    }
    *(volatile int *)&xx;
    *(volatile int *)&xx;
    *(volatile int *)&xx;
    *(volatile int *)&xx;
    B498900 *s = (B498900 *)((char *)&g_players[g_5577c8] + (5928));
    s->lst_group_into_formation(d, c, b, a, xx);
}
