#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
void G7Gs::script_enum_real_players(GameScript *vm, unsigned tag, lom_svpay payload)
{
    int i = 0;
    char *p = (char *)this + (38136);
    do {
        if ((PF(p, unsigned char, 0x28) & 1) && i != 15 && PF(p, int, 0) >= 0 && PF(p, int, 0) < 8) {
            VM_PUSH_LOCALVAL(vm, 1, i);
            vm->exec_value(tag, payload);
            int t = vm->exit_flag;
            vm->exit_flag = vm->quit_flag;
            if (t != 0)
                return;
        }
        i++;
        p += LOM_PLSTRIDE;
    } while (i < 16);
}
