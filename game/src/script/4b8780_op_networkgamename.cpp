#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/lp64.h"
extern char g_55d470[];
void __cdecl op_networkgamename(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int_tp(v.tag, v.i, &id)) {
        vm->raise_error(0xe);
        return;
    }
    lom_iptr r;
    if (network_session != 0)
        r = ((B4b7bc0 *)network_session)->net_game_name_at(id);
    else
        r = 0;
    if (r == 0) {
        vm->set_error_message((const char *)&g_55d470);
        return;
    }
    VM_PUSH_LOCALVAL(vm, 8, LOM_SVP(LOM_I2P(char *, r)));
}
