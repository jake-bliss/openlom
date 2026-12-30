#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/nfield.h"
struct Rec {
    int a, b, c, d, e, f, g;
};
struct BS {
    Rec *get(int, int, int) __asm__("__ZN8Rec20Arr26building_requirements_findEiii");
};
extern BS g_5cd31c;
struct Self : Entity {
    int building_check_build_cost(Rec **out, int s, int a, int b, lom_iptr p);
};
int Self::building_check_build_cost(Rec **out, int s, int a, int b, lom_iptr p)
{
    char *pl;
    if (LOM_LINKINT((Entity *)p) < 0 || LOM_LINKINT((Entity *)p) >= 16)
        pl = 0;
    else
        pl = (char *)&g_state.players[p];
    Entity *o = building_get_city();
    if (o == 0)
        return 0;
    if (o->get_link() != get_link())
        return 0;
    if (s < 0)
        s = (*(int *)((char *)(void *)((lom_iptr)(o) | 0) + (200)));
    Rec *r = g_5cd31c.get(a, s, b);
    *out = r;
    if (r == 0)
        return 0;
    if (r->d > (*(int *)((char *)(void *)((lom_iptr)(o) | 0) + (328))) * 0x100)
        return 0;
    if (r->e > PF(pl, int, 3392))
        return 0;
    if (r->f > PF(pl, int, 3400))
        return 0;
    return r->g <= PF(pl, int, 3404);
}
