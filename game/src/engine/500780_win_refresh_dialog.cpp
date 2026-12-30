#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g4cclip.h"
struct G10Rw {
    Rect4 *dialog_bounds(Rect4 *r) __asm__("__ZN5G5Win13dialog_boundsEP6G5Rect");
};
struct G10Rg : G4CClip {};
struct __attribute__((aligned(8))) G10Rp {
    char p[0x22fbc];
    char lom_gap_0[852]; G10Rg rg;
    int f505750(unsigned id) __asm__("__ZN5G11Na25ui_any_hit_or_self_505750Ej");
    G10Rw *f5005f0(unsigned id) __asm__("__ZN5G10Tb14win_get_dialogEj");
    void win_refresh_dialog(unsigned id);
};
void G10Rp::win_refresh_dialog(unsigned id)
{
    if (f505750(id)) {
        G10Rw *w = f5005f0(id);
        Rect4 r;
        Rect4 *q = w->dialog_bounds(&r);
        rg.dirty_region_add_rect(*q);
    }
}
