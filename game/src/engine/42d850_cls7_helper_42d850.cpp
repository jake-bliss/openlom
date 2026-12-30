#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g4cclip.h"
struct ImpSet {
    int w[4];
    char lom_gap_0[16]; void *o[4];
    unsigned w20;
};
struct R {
#ifdef __LP64__
    int *a(Rect4 *, int, int) __asm__("__ZN4I5Sw7sw_rectEPiii");
#else
    Rect4 a(int, int);
#endif
};
struct P : G4CClip {};
struct Self {
    void cls7_helper_42d850(P *p, int x, int y);
};
void Self::cls7_helper_42d850(P *p, int x, int y)
{
    if ((*(R * *)&((ImpSet *)this)->o[0]))
#ifdef __LP64__
    {
        Rect4 r;
        (*(R * *)&((ImpSet *)this)->o[0])->a(&r, x, y);
        p->dirty_region_add_rect(r);
    }
#else
        p->dirty_region_add_rect((*(R * *)&((ImpSet *)this)->o[0])->a(x, y));
#endif
}
