#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p4.h"
void __cdecl op_armythiefdex(GameScript *vm)
{
    EngUnit *u;
    if (fetch_unit(vm, &u)) {
        int best = 0;
        int out;
        for (int i = 0, off = 0; i < W4A4_I(u, 152); i++, off += 0x4c) {
            if (((W4a4B525fc0 *)((char *)u + ((lom_ix(off) - 0) / 76 * 120 + 0) + (384)))->f525fc0() == 2) {
                ((W4a4B527e90 *)((char *)u + ((lom_ix(off) - 0) / 76 * 120 + 0) + (384)))->unit_get_attr_total(3, &out);
                if (out > best)
                    best = out;
            }
        }
        W4A4_PUSHRET(vm, best);
        vm->throw_error(3);
    }
}
