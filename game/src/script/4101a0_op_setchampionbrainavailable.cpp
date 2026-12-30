#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/lp64.h"
void __cdecl op_setchampionbrainavailable(GameScript *vm)
{
    int flag, id;
    {
        int fx;
        float ff;
        ScriptValue v = ((W2c2VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &flag, &fx, &ff)) goto bad;
    }
    {
        int fx;
        float ff;
        ScriptValue v = ((W2c2VM *)vm)->pop_raise_inline();
        if (!script_value_decode(&v, &id, &fx, &ff)) goto bad;
    }
    {
        lom_iptr o = LOM_P2I(((B40f4e0 *)g_5aeed0)->champion_brain_list_find(id));
        if (o == 0) {
            vm->set_error_message(g_5557ac);
            VM_PUSH_LOCALVAL(vm, 1, 0);
            return;
        }
        if (flag != 0)
            *(unsigned *)(o + 0x10) |= 1;
        return;
    }
bad:
    vm->error_code = 0xe;
    vm->report();
    vm->error_code = 0;
    vm->error_aux = 0;
}
