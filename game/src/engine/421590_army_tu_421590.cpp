#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Self {
    int army_tu_421590();
#ifdef __LP64__
    void a(int) __asm__("__ZN5Ent4114army_set_stateEi");
#else
    int a(int);
#endif
};
int Self::army_tu_421590()
{
#ifdef __LP64__
    if (PF(this, int, 392) <= 0)
        a(8);
    else
        a(7);
    return 0;
#else
    if (PF(this, int, 0xc8) <= 0)
        return a(8);
    return a(7);
#endif
}
