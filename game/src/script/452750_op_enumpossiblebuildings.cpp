#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_g.h"
#include "../../include/lom/lp64.h"
void __cdecl op_enumpossiblebuildings(GameScript *vm)
{
    ScriptValue v = ((OgVM *)vm)->pop_raise_inline();
    if (vmc_41da00(vm) == 0) {
        if ((char)v.tag != 6 || (v.tag & 0x100)) {
            vm->throw_error(0x12);
            v.tag = 0;
        }
    } else {
        v.tag = 0;
    }
    if ((char)v.tag == 6 && !(v.tag & 0x100)) {
        int id;
        {
            ScriptValue w = vm->pop_inline();
            if (!vmc_dec_int(&w, &id)) { vm->throw_error(0xe); return; }
        }
        Entity *c = g_state.lookup_city(id, 3);
        Entity *b = g_state.lookup_bldg(id, 7);
        if (c != 0)
            ((OgCity *)c)->city_enum_possible_buildings(vm, v.tag, LOM_SVV(v));
        else if (b != 0)
            ((OgB *)b)->f43e910(vm, v.tag, LOM_SVV(v));
        else
            vm->set_error_message(g_557540);
    }
}
