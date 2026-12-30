#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap178.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
extern GameStateB9 g_5aa12c;
void __cdecl city_set_data_field(City *city, int plr, int sel, GameScript *vm)
{
    int a, b;
    float f;
    if (city == 0) {
        vm->set_error_message("setcitydata - no city");
        vm->pop_inline();
        return;
    }
    switch (sel) {
    case 0: {
        if (plr < 0 || plr >= 16) {
            vm->set_error_message("setcitydata - invalid player reference");
            vm->pop_inline();
            return;
        }
        ScriptValue t = vm->pop();
        if (script_value_decode(&t, (int *)((char *)city + (204) + (lom_cm(lom_offmap178_v, lom_offmap178_s, 178, 132 + lom_ix(plr * 4)) - 204)), &b, &f) == 0)
            vm->throw_error(0xe);
        return;
    }
    case 1: {
        ScriptValue t = vm->pop();
        if (script_value_decode(&t, (int *)((char *)city + (176)), &b, &f) == 0)
            vm->throw_error(0xe);
        return;
    }
    case 2: {
        ScriptValue t = vm->pop();
        if (script_value_decode(&t, (int *)((char *)city + (184)), &b, &f) == 0)
            vm->raise_error(0xe);
        return;
    }
    case 3: {
        ScriptValue t = vm->pop();
        if (script_value_decode(&t, (int *)((char *)city + (188)), &b, &f) == 0) {
            vm->raise_error(0xe);
            return;
        }
        city->vslot11();
        return;
    }
    case 4: {
        ScriptValue t = vm->pop();
        if (script_value_decode(&t, (int *)((char *)city + (192)), &b, &f) == 0)
            vm->raise_error(0xe);
        return;
    }
    case 5: {
        ScriptValue t = vm->pop();
        if (script_value_decode(&t, (int *)((char *)city + (196)), &b, &f) == 0)
            vm->raise_error(0xe);
        return;
    }
    case 6: {
        ScriptValue t = vm->pop();
        if (script_value_decode(&t, (int *)((char *)city + (200)), &b, &f) == 0) {
            vm->raise_error(0xe);
            return;
        }
        city->vslot11();
        return;
    }
    case 8: {
        ScriptValue t = vm->pop();
        char *s;
        if (vmc_41da00(vm) != 0) {
            s = 0;
        } else if ((char)t.tag != 8) {
            vm->raise_error(0xe);
            s = 0;
        } else {
            s = LOM_SVS(char *, t);
        }
        if (s == 0) {
            vm->set_error_message("setcitydata - no string");
            return;
        }
        strncpy((char *)city + (144), s, 0x1d);
        return;
    }
    case 10: {
        ScriptValue t = vm->pop();
        if (script_value_decode(&t, &a, &b, &f) == 0) {
            vm->raise_error(0xe);
            return;
        }
        g_5aa12c.map.move_entity((Entity *)city, city->loc1c, a);
        return;
    }
    case 11:
        vm->pop_int((int *)((char *)city + (1536)));
        return;
    default:
        vm->set_error_message("setcitydata - invalid data id");
        vm->pop();
        return;
    }
}
