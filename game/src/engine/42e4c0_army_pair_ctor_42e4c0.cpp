#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap460.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
G1DArmyPair::G1DArmyPair()
{
    w0 = 0;
    w2 = 0;
    for (int i = 0; i < 15; i++) {
        u[((lom_cm(lom_offmap460_v, lom_offmap460_s, 460, 3000 + lom_ix(i) * 4) - 4832) / 4)] = 0;
        v[i] = 0;
    }
}
