#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d.h"
extern char g_555f80[];
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma intrinsic(memset)
struct B4921c0 { int graphic_new_bargraph(void *) __asm__("__ZN8G6ImpArr20graphic_new_bargraphEl"); };
struct Bg430 {
    int f[8];
    ScriptValue p;
};
void __cdecl op_bargraph(GameScript *vm)
{
    Bg430 b;
    memset(&b, 0, sizeof b);
    int fx;
    float fl;
    {
        ScriptValue v = vm->pop();
        if (!script_value_decode(&v, &b.f[7], &fx, &fl))
            goto err;
    }
    {
        ScriptValue v = vm->pop();
        if (!script_value_decode(&v, &b.f[6], &fx, &fl))
            goto err;
    }
    {
        ScriptValue v = vm->pop();
        if (!script_value_decode(&v, &b.f[5], &fx, &fl))
            goto err;
    }
    {
        ScriptValue v = vm->pop();
        if (!script_value_decode(&v, &b.f[4], &fx, &fl))
            goto err;
    }
    {
        ScriptValue v = vm->pop();
        if (!script_value_decode(&v, &b.f[3], &fx, &fl))
            goto err;
    }
    if (0) {
    err:
        vm->throw_error(0xe);
        return;
    }
    b.p = vm->pop_inline();
    {
        ScriptValue v = vm->pop();
        if (!script_value_decode(&v, &b.f[1], &fx, &fl)) {
            vm->raise_error(0xe);
            return;
        }
    }
    {
        ScriptValue v = vm->pop();
        if (!script_value_decode(&v, &b.f[0], &fx, &fl)) {
            vm->raise_error(0xe);
            return;
        }
    }
    if ((b.p.tag & 0xff) != 6 || (b.p.tag & 0x100)) {
        if (script_value_decode(&b.p, &b.f[2], &fx, &fl) == 0) {
            vm->set_error_message(g_555f80);
            return;
        }
    } else {
        b.f[2] = 0;
    }
    int r = ((B4921c0 *)&g_reg_5a7b50)->graphic_new_bargraph(&b);
    do { if ((vm)->sp != 0) { ScriptValue *s_ = (vm)->stack; int n_ = (vm)->sp - 1; (vm)->sp = n_; lom_cst(8, &(s_[n_].tag),  ((1))); lom_cst(8, &(s_[n_].i),  ((r))); } else { (vm)->raise_error(3); } } while (0);
}
