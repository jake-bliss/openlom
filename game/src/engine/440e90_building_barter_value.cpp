#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern GameScript *g_vm;
extern ScriptValue g_579068;
struct Self : Entity {
    int building_barter_value();
};
int Self::building_barter_value()
{LOM_UNSHIFTED("src/eng/434100_item_dispatch_434100.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as A:__ZN4Self21building_barter_valueEv:t"); LOM_UNSHIFTED("src/eng/440e90_building_barter_value.cpp: view parted pointee: T:G2rU@src/eng/4498d0_army_can_benefit_from_building.cpp + 0x0 as A:__ZN4Self21building_barter_valueEv:t");
    ScriptValue pv;
    pv.tag = 1;
    pv.i = lom_cld(8, &(id));
    GameScript *pvm = g_vm;
    if (pvm->sp != 0) {
        ScriptValue *s_ = pvm->stack;
        int n_ = pvm->sp - 1;
        pvm->sp = n_;
        s_[n_] = pv;
    } else {
        pvm->throw_error(3);
    }
    g_vm->exec_value_sv(g_579068);
    GameScript *vm = g_vm;
    ScriptValue v = vm->pop_inline();
    int r = v.i;
    switch (v.tag & 0xff) {
    case 4:
        return (int)v.f;
    case 2:
        return r >> 8;
    case 1:
        goto done;
    }
    vm->throw_error(0xe);
    r = 1;
done:
    return r;
}
