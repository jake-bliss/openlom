#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_c.h"
static inline int dec_to(const ScriptValue *p, int *o)
{
    switch (p->tag & 0xff) {
    case 1: *o = lom_cld(8, &(p->i)); return 1;
    case 2: *o = p->i >> 8; return 1;
    case 4: *o = (int)p->f; return 1;
    }
    return 0;
}
void __cdecl op_setsatellitechildoffsets(GameScript *vm)
{
    OffPair *p;
    for (p = &satellite_child_offsets[2]; p >= &satellite_child_offsets[0]; p--) {
        ScriptValue v1 = vm->pop_inline();
        if (!dec_to(&v1, &p->b)) {
            vm->throw_error(0xe);
            return;
        }
        ScriptValue v2 = vm->pop_inline();
        if (!dec_to(&v2, &p->a)) {
            vm->throw_error(0xe);
            return;
        }
    }
}
