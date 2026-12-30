#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b4.h"
void __cdecl op_enumaiterrainsprites(GameScript *vm)
{LOM_UNSHIFTED("src/vm/4fd280_op_enumaiterrainsprites.cpp: view parted flow: T:A6@src/eng/41a7d0_army_vslot6_41a7d0.cpp + 0x0 as T:W4b4TSprite#54ad1ce5");
    ScriptValue p = ((W2d1VM *)vm)->pop_raise_inline();
    if (vmc_41da00(vm) == 0) {
        if ((char)p.tag == 6 && !(p.tag & 0x100))
            goto ok;
        vm->raise_error(0x12);
    }
    p.tag = 0;
ok:
    if (W2c1ClrErr(vm))
        return;
    W4b4TSprite *e = ((W4b4TSList *)map_entity_table)->f4fbe60(0, 1);
    while (e != 0) {
        W4b4TSprite *next = ((W4b4TSList *)map_entity_table)->f4fbe60(e, 1);
        if (e->ai >= 0 && (!(e->flags & 0x80) || e->f50c7f0())) {
            VM_PUSH_LOCALVAL(vm, 1, e->id);
            vm->exec_value_sv(p);
            int f = vm->exit_flag;
            vm->exit_flag = vm->quit_flag;
            if (f)
                return;
        }
        e = next;
    }
}
