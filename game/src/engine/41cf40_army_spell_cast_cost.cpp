#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) Msg {
    int id;
    int *m() __asm__("__ZN4G10Q20combat_lookup_4f1df0Ev");
};
struct Tbl {
    Entity *a(int) __asm__("__ZN1T12cls4_get_recEi");
};
struct O {
    int id;
};
struct Q {
    void *a() __asm__("__ZN5G12Sl7f529180Ev");
    void b() __asm__("__ZN5G11Id20unit_type_get_recordEv");
};
struct __attribute__((aligned(8))) R {
    int pad[6];
    char lom_gap_0[8]; int f18;
};
extern Tbl spell_table;
R *__cdecl h427b80(int) __asm__("__Z12art_type_defi");
struct Self : ArmyA {
    int army_spell_cast_cost(Msg *m);
};
int Self::army_spell_cast_cost(Msg *m)
{
    Entity *e = spell_table.a(m->id);
    if (!e)
        return 0;
    int idx = PF(m, int, 80);
    if (idx < 0)
        idx = 0;
    O *o = (O *)((Msg *)m)->m();
    Q *s = (Q *)&slots[idx];
    void *r = s->a();
    s->b();
    int v = e->f18;
    if (o) {
        if (h427b80(o->id)->f18 & 0x60000) {
            h427b80(o->id);
            h427b80(o->id);
        } else
            v = 0;
    } else if (!r)
        return 0;
    return v;
}
