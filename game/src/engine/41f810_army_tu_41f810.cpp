#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Msg {
    int id, f4;
};
struct E {
    void a(int) __asm__("__ZN5Ent4114army_set_stateEi");
};
int __stdcall army_tu_41f810(Msg *m)
{
    E *e = (E *)g_state.find(m->id, 0);
    if (!e)
        return 0;
    e->a(m->f4);
    return 1;
}
