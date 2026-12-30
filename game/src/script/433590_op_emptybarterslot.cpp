#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_emptybarterslot(GameScript *vm)
{
    ScriptValue v = ((W2c4VM *)vm)->pop_raise_inline();
    int id, fx;
    float ff;
    if (!script_value_decode(&v, &id, &fx, &ff)) {
        vm->throw_error(0xe);
        return;
    }
    char *p = ((B432a60 *)g_584cd4)->barter_item_for_current_player(id, 0);
    int i;
    for (i = 0, p += 4; i < 7; i++, p += 6) {
        if (*p == 0) {
            VM_PUSH_LOCALVAL(vm, 1, i);
            return;
        }
    }
    VM_PUSH_LOCALVAL(vm, 1, -1);
}
