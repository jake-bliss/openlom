#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_owner.h"
struct PoolQ {
    int graphic_new_imp(lom_iptr a, lom_iptr b) __asm__("__ZN8G6ImpArr15graphic_new_impEll");
    LOM_VPI graphic_get_imp(int a) __asm__("__ZN8G6ImpArr15graphic_get_impEi");
};
struct ItemQ {
    int f49b450(lom_iptr a, int b) __asm__("__ZN4E2Sn7sn_loadEPhPi");
};
extern PoolQ imp_table;
extern int sprite_zoom_mode;
#include "../../include/lom/game/records/G7S12.h"
struct TspX : G7S12 {
    lom_uptr f50ce50(int s) __asm__("__ZN4Self17tsprite_tu_50ce50Ei");
    int tsprite_tu_50cf40();
};
int TspX::tsprite_tu_50cf40()
{
    if (a28 < 0) {
        lom_uptr r = f50ce50(sprite_zoom_mode);
        if (!r)
            return -1;
        a28 = imp_table.graphic_new_imp(r, 0);
        a2c = sprite_zoom_mode;
        return a28;
    }
    if (a2c != sprite_zoom_mode) {
        lom_uptr e = f50ce50(sprite_zoom_mode);
        if (!e)
            return -1;
        ItemQ *it = (ItemQ *)imp_table.graphic_get_imp(a28);
        if (!it)
            return -1;
        if (!it->f49b450(e, 0))
            return -1;
        a2c = sprite_zoom_mode;
        ((Owner &)g_584ae8).f4f6670((lom_iptr)it);
        return a28;
    }
    return a28;
}
