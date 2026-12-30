#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g4cclip.h"
struct G10Rw {
    G10Rw *dialog_item_at(int i) __asm__("__ZN4G5Ui14dialog_item_atEi");
    Rect4 *dialog_item_bounds(Rect4 *r) __asm__("__ZN5G5Win18dialog_item_boundsEP6G5Rect");
    Rect4 *dialog_bounds(Rect4 *r);
};
struct G10Rg : G4CClip {};
struct __attribute__((aligned(8))) G10Rp {
    char p[0x22fbc];
    char lom_gap_0[852]; G10Rg rg;
    int f505750(unsigned id) __asm__("__ZN5G11Na25ui_any_hit_or_self_505750Ej");
    G10Rw *f5005f0(unsigned id) __asm__("__ZN5G10Tb14win_get_dialogEj");
    void win_refresh_item(unsigned id, int j);
};
void G10Rp::win_refresh_item(unsigned id, int j)
{LOM_UNSHIFTED("src/eng/48dc80_win_dispatch_48dc80.cpp: view unknown step: P:214743@76 + 0x0 as V:__ZN5G10Rp16win_refresh_itemEji:w:51656@src/eng/500710_win_refresh_item.cpp");
    if (f505750(id)) {
        G10Rw *a = f5005f0(id);
        G10Rw *w = a->dialog_item_at(j);
        if (w) {
            Rect4 r;
            Rect4 *q = w->dialog_item_bounds(&r);
            rg.dirty_region_add_rect(*q);
        }
    }
}
