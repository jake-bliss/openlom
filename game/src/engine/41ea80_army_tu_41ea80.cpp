#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Msg {
    int id;
};
struct E {
    void a(int) __asm__("__ZN5Ent4114army_set_stateEi");
};
int __stdcall army_tu_41ea80(Msg *m)
{
    E *e = (E *)g_state.find(m->id, 0);
    if (!e)
        return 0;
    e->a(8);
    return 1;
}
