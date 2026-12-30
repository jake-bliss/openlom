#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/lp64.h"
int G1DArmyPair::autocalc_set_unit_fate(int side, int i, int val)
{
    lom_iptr p;
    G1DArmyPair *t = this;
    switch (side) {
    case 0:
        p = LOM_P2I(this) + ( 4832 );
        break;
    case 1:
        p = LOM_P2I(v);
        t = LOM_I2P(G1DArmyPair *, LOM_P2I(this) + ( 2416 ));
        break;
    default:
        return 0;
    }
    if (i >= 0 && i < PF(t, int, 152)) {
        *LOM_I2P(int *, p + i * 4) = val;
        return 1;
    }
    return 0;
}
