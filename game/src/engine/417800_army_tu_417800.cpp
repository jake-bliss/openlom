#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_G8Tn.h"
extern int g_5867a0;
struct PlX : G8Tn {
};
struct ObX {
    void path_pool_release_path(void *a) __asm__("__ZN7G1CRuns22path_pool_release_pathEPi");
};
extern ObX path_step_pool;
struct ArmyX : Entity {
    void army_tu_417800(lom_iptr);
};
void ArmyX::army_tu_417800(lom_iptr)
{
    g_5867a0 = lom_cld(8, &(id));
    int v = EF(int, 2212);
    lom_cst(8, &((*(int *)((char *)this + (176)))),  (0));
    EF(int, 184) = 0;
    EF(int, 188) = 0;
    EF(int, 2208) = -1;
    if (v >= 0) {
        PlX *pl = (owner >= 0 && owner < 16) ? (PlX *)&g_state.players[owner] : 0;
        if (pl)
            pl->f4bb140(this);
    }
    int w = EF(int, 2184);
    EF(int, 2212) = -1;
    if (w >= 0)
        path_step_pool.path_pool_release_path(&EF(int, 2184));
}
