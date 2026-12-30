#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g6sw.h"
struct Sub2 : G6Sw {};
struct ImpSet {
    int w[4];
    char lom_gap_0[16]; Sub2 *o[4];
};
struct ArmyH : ArmyA {
    int fx_set_intersects_rect(int *r, int x, int y);
};
int ArmyH::fx_set_intersects_rect(int *r, int x, int y)
{
    if (((ImpSet *)this)->o[0] != 0) {
        Rect4 t;
        Rect4 b;
        b = *((ImpSet *)this)->o[0]->sw_rect(&t, x, y);
        if (b.c >= r[0] && b.d >= (LOM_UNSHIFTED("src/eng/42da60_fx_set_intersects_rect.cpp:21: []: object of unknown layout"), r[1]) && b.a <= (LOM_UNSHIFTED("src/eng/42da60_fx_set_intersects_rect.cpp:21: []: object of unknown layout"), r[2]) && b.b <= (LOM_UNSHIFTED("src/eng/42da60_fx_set_intersects_rect.cpp:21: []: object of unknown layout"), r[3]))
            return 1;
    }
    if (((ImpSet *)this)->o[1] != 0) {
        Rect4 t;
        Rect4 b;
        b = *((ImpSet *)this)->o[1]->sw_rect(&t, x, y);
        if (b.c >= r[0] && b.d >= (LOM_UNSHIFTED("src/eng/42da60_fx_set_intersects_rect.cpp:28: []: object of unknown layout"), r[1]) && b.a <= (LOM_UNSHIFTED("src/eng/42da60_fx_set_intersects_rect.cpp:28: []: object of unknown layout"), r[2]) && b.b <= (LOM_UNSHIFTED("src/eng/42da60_fx_set_intersects_rect.cpp:28: []: object of unknown layout"), r[3]))
            return 1;
    }
    if (((ImpSet *)this)->o[2] != 0) {
        Rect4 t;
        Rect4 b;
        b = *((ImpSet *)this)->o[2]->sw_rect(&t, x, y);
        if (b.c >= r[0] && b.d >= (LOM_UNSHIFTED("src/eng/42da60_fx_set_intersects_rect.cpp:35: []: object of unknown layout"), r[1]) && b.a <= (LOM_UNSHIFTED("src/eng/42da60_fx_set_intersects_rect.cpp:35: []: object of unknown layout"), r[2]) && b.b <= (LOM_UNSHIFTED("src/eng/42da60_fx_set_intersects_rect.cpp:35: []: object of unknown layout"), r[3]))
            return 1;
    }
    if (((ImpSet *)this)->o[3] != 0) {
        Rect4 t;
        Rect4 b;
        b = *((ImpSet *)this)->o[3]->sw_rect(&t, x, y);
        if (b.c >= r[0] && b.d >= (LOM_UNSHIFTED("src/eng/42da60_fx_set_intersects_rect.cpp:42: []: object of unknown layout"), r[1]) && b.a <= (LOM_UNSHIFTED("src/eng/42da60_fx_set_intersects_rect.cpp:42: []: object of unknown layout"), r[2]) && b.b <= (LOM_UNSHIFTED("src/eng/42da60_fx_set_intersects_rect.cpp:42: []: object of unknown layout"), r[3]))
            return 1;
    }
    return 0;
}
