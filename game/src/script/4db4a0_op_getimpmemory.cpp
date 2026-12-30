#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
extern char g_57278c[];
#ifdef __LP64__
#include "../../include/lom/g6imp.h"
struct HsImpRes {
    G6ImpEnt e;
    char pc[16];
    int sz;
};
#endif
void __cdecl op_getimpmemory(GameScript *vm)
{
    ScriptValue v = ((W2c3VM *)vm)->pop_raise_inline();
    int id, fx;
    float ff;
    if (!script_value_decode(&v, &id, &fx, &ff)) {
        vm->error_code = 0xe;
        goto report;
    }
    {
        int *o = (int *)((B492850 *)imp_table)->graphic_get_imp(id);
        if (o == 0) {
            vm->set_error_message(g_57278c);
            VM_PUSH_LOCALVAL(vm, 1, 0);
            return;
        }
        int r = 0x124;
        if (lom_cld(8, &(o[0])) != 0)
#ifdef __LP64__
            r = (*(HsImpRes **)o)->sz + 0x124;
#else
            r = *(int *)(o[0] + 0x18) + 0x124;
#endif
        if (lom_cld(8, &(o[(2)])) != 0)
            r += o[(4)] * 4;
        VM_PUSH_LOCALVAL(vm, 1, r);
        return;
    }
report:
    vm->report();
    vm->error_code = 0;
    vm->error_aux = 0;
}
