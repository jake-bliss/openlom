#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g6sn.h"
struct R50cff0 { G6Sn *graphic_get_imp(int) __asm__("__ZN8G6ImpArr15graphic_get_impEi"); };
extern R50cff0 imp_table;
extern ResMgr g_584ae8x;
#include "../../include/lom/game/records/G7S12.h"
struct T50cff0 : G7S12 { void tsprite_tu_50cff0(); };
void T50cff0::tsprite_tu_50cff0()
{
    G6Sn *p = imp_table.graphic_get_imp(a28);
    if (p) {
        p->imp_free();
        a2c = -1;
        g_584ae8x.state_reset_4f6670(p);
    }
}
