#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
extern G12Ob2 g_5a9ddc;
struct __attribute__((aligned(8))) D2Ob5 : Entity {
    int f420970() __asm__("__ZN4Self27army_can_move_any_directionEv");
    void f41fda0() __asm__("__ZN5Ar41f16army_center_viewEv");
};
struct D2Sel : G12Z7 {
    void f52b6f0(int id, int k) __asm__("__ZN4E4Ms18mark_select_52b6f0Eij");
    void sel_next();
};
void D2Sel::sel_next()
{
    int done = 0;
    int prev = sel_get_current_army_id();
    int first = prev;
    int cur;
    int id;
    int hi;
    D2Ob5 *o;
    if (prev == -1) {
        hi = map_entity_high_index;
        id = g_5ae998;
        if (id > hi)
            goto end;
    top:
        o = (D2Ob5 *)map_entity_table.f4f6000(id);
        if (o != 0 && o->class_id == 0 && o->owner == f00 && o->f420970() != 0 && (o->flags & 0x1c00000) == 0) {
            f52b6f0(o->id, 0);
            if (f2e8 != 6)
                o->f41fda0();
            g_5a9ddc.f4ba870();
            g12_5ae958.f47af50();
            return;
        }
        id++;
        if (id > hi)
            goto end;
        goto top;
    } else {
        do {
            cur = map_entity_table.f41fde0(f00, prev);
            o = (D2Ob5 *)((G12Cb *)&g_5aa12c)->f485080(cur, 0x3f);
            if (o == 0) {
                done = 1;
            } else if (o->f420970() != 0 && (o->flags & 0x1c00000) == 0) {
                f52b6f0(cur, 0);
                if (f2e8 != 6)
                    o->f41fda0();
                g_5a9ddc.f4ba870();
                done = 1;
            }
            if (cur == first)
                done = 1;
            if (cur == prev)
                done = 1;
            prev = cur;
        } while (!done);
        g12_5ae958.f47af50();
    }
end:;
}
