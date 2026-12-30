#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/game/script/ops_w2d_p2.h"
void __cdecl op_isdonegetintoformation(GameScript *vm)
{
    int x;
    struct { int y; float f10; float fc; ScriptValue v; } T;
    T.v = ((W2c1VM *)vm)->pop_raise_inline();
    if (!script_value_decode(&T.v, &T.y, (int *)&T.fc, &T.f10)) {
        vm->throw_error(0xe);
        return;
    }
    T.v = ((W2c1VM *)vm)->pop_raise_inline();
    if (!script_value_decode(&T.v, &x, (int *)&T.f10, &T.fc)) {
        vm->raise_error(0xe);
        return;
    }
    EngPlayerRec *p = (x >= 0 && x < 16) ? &g_players[x] : 0;
    if (p == 0) {
        vm->set_error_message(msg_no_player);
        return;
    }
    char *q = (char *)p + (5928);
    if (q == 0)
        return;
    if (((B498720_d2 *)q)->lst_group_formation_done(T.y) != 0) {
        VM_PUSH_LOCALVAL(vm, 1, -1);
    } else {
        VM_PUSH_LOCALVAL(vm, 1, 0);
    }
}
