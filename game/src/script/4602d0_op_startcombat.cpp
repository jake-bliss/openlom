#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b2.h"
#include "../../include/lom/uslot.h"
extern "C" void lom_trail(const char *);
void __cdecl op_startcombat(GameScript *vm)
{
    lom_trail("battle: attack chosen (script)");
    ScriptValue v = vm->pop_inline();
    int id;
    if (!vmc_dec_int_v(v, &id)) {
        vm->throw_error(0xe);
        return;
    }
    char *d = ((W4b2_4f6000 *)map_entity_table)->f4f6000(id);
    EngUnit *u;
    if (!fetch_unit(vm, &u))
        return;
    char *a = (char *)u;
    if (a == 0) {
        vm->set_error_message(g_557780);
        return;
    }
    if (*(unsigned *)(a + (96)) & 0x1c00000) {
        vm->set_error_message(g_55776c);
        return;
    }
    if (d == 0) {
        vm->set_error_message(g_557760);
        return;
    }
    if (*(int *)(a + (80)) == *(int *)(d + (80))) {
        vm->set_error_message(g_557750);
        return;
    }
    if (*(int *)((char *)u + (144)) == ((W2bV3c *)d)->s15()) {
        vm->set_error_message(g_557734);
        return;
    }
    ((W4b2_45c5e0 *)g_5aa12c)->f45c5e0(LOM_UREALID(u), *(int *)(d + ( 80 )), 0);
}
