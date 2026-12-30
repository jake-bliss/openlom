#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b1.h"
#include "../../include/lom/direct.h"
void __cdecl op_enterbuilding(GameScript *vm)
{LOM_UNSHIFTED("src/vm/43f6d0_op_enterbuilding.cpp: view parted flow: V:__Z16op_enterbuildingP10GameScript:e:94453@src/vm/43f6d0_op_enterbuilding.cpp + 0x0 as A:__ZN4Self16bldg_link_43d490EP6Entity:t");
    int a;
    struct { int b; float f; int fx; ScriptValue v; } T;
    W4B1_POPR(vm, T.v);
    if (!script_value_decode(&T.v, &a, &T.fx, &T.f)) {
        vm->error_code = 0xe;
        vm->report();
        vm->error_code = 0;
        vm->error_aux = 0;
        return;
    }
    W4B1_POPR(vm, T.v);
    if (!script_value_decode(&T.v, &T.b, (int *)&T.f, (float *)&T.fx)) {
        vm->raise_error(0xe);
        return;
    }
    char *army = ((B482ac0 *)g_5aa12c)->f482ac0(a, 0);
    if (army == 0)
        OutputDebugStringA(g_556668);
    char *e = ((B482ac0 *)g_5aa12c)->f482ac0(T.b, 2);
    if (e != 0) {
        if (((W2bV3c *)e)->s15() == g_5a7d90[local_player_record_index].f0
            && ((W2bV3c *)army)->s15() != g_5a7d90[local_player_record_index].f0
            && (*(unsigned char *)(e + (96)) & 2))
            ((W4b1_52bb10 *)&g_5a7d90[local_player_record_index])->f52bb10(*(int *)(e + (80)), -1);
        ((W4b1_4225a0 *)army)->f4225a0(e, 0);
    }
}
