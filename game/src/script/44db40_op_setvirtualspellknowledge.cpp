#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/script/ops_c.h"
#ifdef __LP64__
extern "C" void lom_log(int, const char *, ...);
#endif
void __cdecl op_setvirtualspellknowledge(GameScript *vm)
{
    ScriptValue a = vm->pop_inline();
    int val;
    if (!vmc_dec_int(&a, &val)) {
        vm->throw_error(0xe);
        return;
    }
    ScriptValue b = vm->pop_inline();
    int idx;
    if (!vmc_dec_int(&b, &idx)) {
        vm->throw_error(0xe);
        return;
    }
#ifdef __LP64__
    if (idx < 0 || idx >= 0xa8) {
        static int said;
        if (!said++) lom_log(1, "setvirtualspellknowledge: the army keeps 168 spells, so spell %d and any others outside them are left out", idx);
        return;
    }
#endif
    g_586a4c[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5794380 + lom_ix(idx) * 4) - 5827892) / 4)] = val;
}
