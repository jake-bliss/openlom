#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
void __cdecl op_numarmiesingroup(GameScript *vm)
{
    ScriptValue v = ((W2c3VM *)vm)->pop_raise_inline();
    int id, fx;
    float ff;
    if (!script_value_decode(&v, &id, &fx, &ff)) {
        vm->error_code = 0xe;
        goto report;
    }
    {
        EngPlayerRec *p = (g_combat_none >= 0 && g_combat_none < 16) ? &g_players[g_combat_none] : 0;
        if (p == 0) {
            vm->set_error_message(msg_no_player);
        } else {
            char *grp = (char *)p + (5928);
            if (grp != 0) {
                int r = ((B4988d0 *)grp)->lst_group_army_count(id);
                VM_PUSH_LOCALVAL(vm, 1, r);
                return;
            }
        }
        return;
    }
report:
    vm->report();
    vm->error_code = 0;
    vm->error_aux = 0;
}
