#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w3a3.h"
void __cdecl op_createingamemessage(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int a;
    if (!vmc_dec_int(&v, &a)) {
        vm->throw_error(0xe);
        return;
    }
    if (g_5aa710 == 0)
        ((B4b28b0 *)g_5aa12c)->ui_create_ingame_message_box(a);
}
