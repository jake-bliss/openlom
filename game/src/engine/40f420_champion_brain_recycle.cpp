#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/lp64.h"
void G1CListC::champion_brain_recycle(G1CNodeC *n)
{
    n->f4c = LOM_P2I(pool);
    pool = n;
}
