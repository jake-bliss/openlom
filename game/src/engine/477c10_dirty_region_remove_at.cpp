#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/lp64.h"
void G4CRl::dirty_region_remove_at(int i)
{
    int *base = arr;
    int *p1 = LOM_I2P(int *, i * 0x10 + LOM_P2I(base));
    int *p2;
    int m;
    area = area - ((p1[3] - p1[1]) + 1) * ((p1[2] - p1[0]) + 1);
    m = n + -1;
    n = m;
    if (i < m) {
        p2 = LOM_I2P(int *, m * 0x10 + LOM_P2I(base));
        *p1 = *p2;
        p1[1] = p2[1];
        p1[2] = p2[2];
        p1[3] = p2[3];
    }
}
