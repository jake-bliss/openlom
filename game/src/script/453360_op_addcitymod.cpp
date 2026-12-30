#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2d_p1.h"
#include "../../include/lom/lp64.h"
extern int city_mod_memory_bytes;
struct __attribute__((aligned(8))) B453360 {
    int d[9];
    char lom_gap_0[4]; int f24;
    B453360()
    {
        city_mod_memory_bytes += 0x28;
        lom_cst(8, &(f24),  (0));
    }
    ~B453360() { city_mod_memory_bytes -= 0x28; }
    void f452fc0(LOM_VPI) __asm__("__ZN9G2dModSrc12city_mod_addEP7G2dCity");
};
void __cdecl op_addcitymod(GameScript *vm)
{
    B453360 o;
    {
        ScriptValue s = vm->pop();
        int a;
        float g;
        if (!script_value_decode(&s, &a, &o.d[5], &g)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue s = vm->pop();
        int a;
        float g;
        if (!script_value_decode(&s, &a, &o.d[4], &g)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue s = vm->pop();
        int a;
        float g;
        if (!script_value_decode(&s, &a, &o.d[3], &g)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue s = vm->pop();
        int a;
        float g;
        if (!script_value_decode(&s, &a, &o.d[2], &g)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue s = vm->pop();
        int a;
        float g;
        if (!script_value_decode(&s, &a, &o.d[1], &g)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue s = vm->pop();
        int a;
        float g;
        if (!script_value_decode(&s, &o.d[6], &a, &g)) {
            vm->raise_error(0xe);
            return;
        }
    }
    {
        ScriptValue s = vm->pop();
        int a;
        float g;
        if (!script_value_decode(&s, &o.d[8], &a, &g)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue s = vm->pop();
        int a;
        float g;
        if (!script_value_decode(&s, &o.d[7], &a, &g)) {
            vm->throw_error(0xe);
            return;
        }
    }
    EngKind3 *k;
    if (fetch_kind3(vm, &k))
        o.f452fc0(LOM_PARG(k));
}
