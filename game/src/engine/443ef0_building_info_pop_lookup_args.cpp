#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/script_push.h"
extern char g_msg_556778[];
struct BS {
    lom_iptr get(int, int, int, int) __asm__("__ZN4Self14bldg_tu_43c360Eiiii");
};
extern BS g_5cd310;
int __cdecl building_info_pop_lookup_args(GameScript *vm, lom_iptr *out)
{
    unsigned tg;
    int pl;
    int a, c;
    ScriptValue sv;
    int s, fx;
    float ff;
    LOM_POP_RAW(vm, tg, pl);
    switch (tg & 0xff) {
    case 1:
        a = pl;
        break;
    case 2:
        a = pl >> 8;
        break;
    case 4:
        a = (int)*(float *)&pl;
        break;
    default:
        goto err;
    }
    LOM_POP_TAG_SVW(vm, sv);
    if (!script_value_decode(&sv, &s, &fx, &ff)) {
        vm->throw_error(0xe);
        return 0;
    }
    LOM_POP_RAW(vm, tg, pl);
    switch (tg & 0xff) {
    case 1:
        c = pl;
        break;
    case 2:
        c = pl >> 8;
        break;
    case 4:
        c = (int)*(float *)&pl;
        break;
    default:
        goto err;
    }
    {
        lom_iptr r = g_5cd310.get(s, s, c, a);
        *out = r;
        if (r == 0) {
            vm->set_error_message(g_msg_556778);
            return 0;
        }
        return 1;
    }
err:
    vm->raise_error(0xe);
    return 0;
}
