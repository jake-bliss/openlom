#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_g.h"
#include "../../include/lom/types/army_unit.h"
struct OgMapN : Map { int nb(int loc, int dir) { return neighbours[loc * 8 + dir]; } };
void __cdecl op_kickarmyout(GameScript *vm)
{
    EngUnit *u;
    if (fetch_unit(vm, &u)) {
        int r = ((ArmyUnit *)u)->army_nearest_free_loc(g_state.map.neighbours[((OG_FLD(u, 136) - 4) & 7) + OG_FLD(u, 56) * 8]);
        ((OgUk *)u)->f420b80(r, 0, -1, -1, -1, 0);
    }
}
