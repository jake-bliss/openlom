#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b2.h"
struct W4b2Hot {
    int key;
    ScriptValue val;
    W4b2Hot() { f49a500(); }
    ~W4b2Hot() __asm__("__lom_thisret___Z7op_noopP10GameScript");
    void f49a500() __asm__("__ZN4G6HkC1Ev");
};
struct W4b2_49a410 { int hotkey_table_get(W4b2Hot *h, int key) __asm__("__ZN5G6Tab16hotkey_table_getEP4G6Hki"); };
void __cdecl op_gethotkey(GameScript *vm)
{
    W4b2Hot h;
    int key, mod;
    {
        ScriptValue v;
        W4B2_POP(vm, v, raise_error);
        int fx;
        float ff;
        if (!script_value_decode(&v, &key, &fx, &ff)) {
            vm->throw_error(0xe);
            return;
        }
    }
    {
        ScriptValue v;
        W4B2_POP(vm, v, raise_error);
        int fx;
        float ff;
        if (!script_value_decode(&v, &mod, &fx, &ff)) {
            vm->throw_error(0xe);
            return;
        }
    }
    if (mod == 0)
        key += 1000;
    int ok = ((W4b2_49a410 *)hotkey_table)->hotkey_table_get(&h, key);
    if (ok != 0) {
        W4B2_PUSHV(vm, h.val);
    } else {
        VM_PUSH_LOCALVAL(vm, 1, -1);
    }
}
