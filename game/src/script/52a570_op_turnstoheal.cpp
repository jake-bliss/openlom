#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b4.h"
#include "../../include/lom/lp64.h"
void __cdecl op_turnstoheal(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    GameScript *g = vm;
    struct { W4b4Unit *u; int b, c, max, cur, a, d; } T;
    if (!fetch_unit2(g, (EngUnit **)&T.u, LOM_SLOT_ADDR(vm)))
        return;
    int r = 0;
    T.u->slots[LOM_SLOT(vm)].f522000(&T.cur, &T.max);
    if (T.cur < T.max) {
        r = 1;
        T.a = 0;
        T.u->slots[LOM_SLOT(vm)].unit_get_attr_total(0x2e, &T.a);
        T.b = 0;
        T.c = 0;
        T.d = 0;
        T.u->slots[LOM_SLOT(vm)].unit_get_attr_total(0x3d, &T.b);
        if (*(unsigned *)((char *)T.u + (96)) & 0x1c00000)
            T.u->slots[LOM_SLOT(vm)].unit_get_attr_total(0x3f, &T.c);
        T.b += T.c;
        T.u->slots[LOM_SLOT(vm)].unit_get_attr_total(0x3e, &T.d);
        int t = T.d;
        if (*(int *)T.u->slots[LOM_SLOT(vm)].p0c == T.a)
            t = T.b;
        int need = T.max - T.cur - t;
        if (T.b < 1)
            r = -1;
        else if (need > 0)
            r = (need - 1 + T.b) / T.b + 1;
    }
    do { int _n = (g)->sp; if (_n != 0) { _n--; (g)->sp = _n; lom_cst(8, &((g)->stack[_n].tag),  ((1))); lom_sv_put((g)->stack[_n], (r)); } else { (g)->throw_error(3); } } while (0);
}
