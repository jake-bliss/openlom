#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
G7Imp *G7Imp::imp_player_scalar_dtor(unsigned char fl)
{
    f49c900();
    if (fl & 1)
        imp_player_free(this);
    return this;
}
