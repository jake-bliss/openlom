#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
G1CRuns::~G1CRuns()
{
    path_pool_free();
}
