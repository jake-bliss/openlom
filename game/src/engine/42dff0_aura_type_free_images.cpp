#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/aura_view.h"
void G1DSp::aura_type_free_images()
{
    LOM_IWSELF(VG1DSp, self, this);
    aura_type_free_image(&lom_cwat<(4)>((char *)lom_civ(self) + (76), (4)), (unsigned *)&lom_cwat<(4)>((char *)lom_civ(self) + (84), (4)));
    aura_type_free_image(&lom_cwat<(4)>((char *)lom_civ(self) + (72), (4)), (unsigned *)&lom_cwat<(4)>((char *)lom_civ(self) + (80), (4)));
    aura_type_free_image(&lom_cwat<(4)>((char *)lom_civ(self) + (92), (4)), (unsigned *)&lom_cwat<(4)>((char *)lom_civ(self) + (100), (4)));
    aura_type_free_image(&lom_cwat<(4)>((char *)lom_civ(self) + (88), (4)), (unsigned *)&lom_cwat<(4)>((char *)lom_civ(self) + (96), (4)));
}
