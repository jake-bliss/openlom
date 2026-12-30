#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/aura_view.h"
#ifdef __LP64__
#define LOM_RT int
#define LOM_RETURN return
#else
#define LOM_RT void
#define LOM_RETURN
#endif
extern G1DCmb g_5aa12c;
LOM_RT G1DSp::f42de70()
{
    LOM_IWSELF(VG1DSp, self, this);
    int st = g_5aa12c.f654;
    aura_type_load_image(&lom_cwat<(4)>((char *)lom_civ(self) + (76), (4)), &lom_cwat<(4)>((char *)lom_civ(self) + (84), (4)), lom_cwat<(8)>((char *)lom_civ(self) + (16), (8)), (int *)lom_cld(8, &(lom_cwat<(8)>((char *)lom_civ(self) + (24), (8)))), st);
    aura_type_load_image(&lom_cwat<(4)>((char *)lom_civ(self) + (72), (4)), &lom_cwat<(4)>((char *)lom_civ(self) + (80), (4)), lom_cwat<(8)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((0) * 4), (8)), (int *)lom_cld(8, &(lom_cwat<(8)>((char *)lom_civ(self) + (8), (8)))), st);
    aura_type_load_image(&lom_cwat<(4)>((char *)lom_civ(self) + (92), (4)), &lom_cwat<(4)>((char *)lom_civ(self) + (100), (4)), lom_cwat<(8)>((char *)lom_civ(self) + (48), (8)), (int *)lom_cld(8, &(lom_cwat<(8)>((char *)lom_civ(self) + (56), (8)))), st);
    return aura_type_load_image(&lom_cwat<(4)>((char *)lom_civ(self) + (88), (4)), &lom_cwat<(4)>((char *)lom_civ(self) + (96), (4)), lom_cwat<(8)>((char *)lom_civ(self) + (32), (8)), (int *)lom_cld(8, &(lom_cwat<(8)>((char *)lom_civ(self) + (40), (8)))), st);
}
