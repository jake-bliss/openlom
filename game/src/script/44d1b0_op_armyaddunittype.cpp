extern "C" void *memmove(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c2.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#endif
void __cdecl op_armyaddunittype(GameScript *vm)
{
    float scr;
    GameScript *g = vm;
    W4c2Sl slot;
    struct { int idx; int pad; int bid; int fx; ScriptValue a; } T;
    char *army;
    W4C2_POPV(g, T.a, T.a);
    if (!script_value_decode(&T.a, &T.idx, &T.fx, &scr)) {
        g->error_code = 0xe;
        goto bad;
    }
    W4C2_POPV(g, T.a, T.a);
    if (!script_value_decode(&T.a, &T.bid, &T.fx, &scr)) {
        g->error_code = 0xe;
        goto bad;
    }
    if (!fetch_unit(g, (EngUnit **)&army))
        return;
    slot.unit_slot_init(T.bid, 0);
    if (T.idx < W4C2_FLD(army, 152)) {
        ((W4c2Sl *)(army + ((lom_ix(T.idx * 0x4c) - 0) / 76 * 120 + 0) + (384)))->unit_slot_release();
#ifdef __LP64__
        lom_urow_copy(lom_urow(army, T.idx), &slot, 1);
#else
        *(W4c2Sl *)(army + T.idx * 0x4c + 0xc4) = slot;
#endif
    } else {
        T.idx = ((W4c2Ar *)army)->f4163a0(&slot);
    }
#ifdef __LP64__
    *lom_uref(&slot, 0x14) = 0;
    *lom_uref(&slot, 0x18) = 0;
    *lom_uref(&slot, 0x1c) = 0;
#else
    slot.d[6] = 0;
    slot.d[7] = 0;
    slot.d[5] = 0;
#endif
    if (g->sp != 0) {
        ScriptValue pv;
        pv.tag = 1;
        pv.i = T.idx;
        int n = g->sp - 1;
        g->sp = n;
        g->stack[n] = pv;
        return;
    }
    g->error_code = 3;
bad:
    g->report();
    g->error_code = 0;
    g->error_aux = 0;
}
