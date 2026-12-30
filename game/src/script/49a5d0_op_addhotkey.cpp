#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c3.h"
void __cdecl op_addhotkey(GameScript *vm)
{
    struct K3 : W4c3Hk { ScriptValue a; };
    struct Fr { int fx; ScriptValue b; K3 k; } F;
    GameScript *g = vm;
    VM_POP_INTO(g, F.b);
    if (W2c1ClrErr(g)) {
        F.b.tag = 0;
    } else if ((char)F.b.tag != 6 || (F.b.tag & 0x100)) {
        g->throw_error(0x12);
        F.b.tag = 0;
    }
    F.k.a = F.b;
    if (!g->pop_int(&F.k.v))
        return;
    VM_POP_INTO(g, F.b);
    int n;
    if (!vmc_dec_int(&F.b, &n)) {
        g->raise_error(0xe);
        return;
    }
    if (n == 0)
        F.k.v += 1000;
    ((W4c3B49A340 *)hotkey_table)->hotkey_table_add(&F.k.v);
}
