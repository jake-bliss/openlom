#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g1dimp.h"
struct ImpSet {
    int w[4];
    char lom_gap_0[16]; void *o[4];
    unsigned w20;
};
struct R {
    int pad[3];
    int fc;
    void a() __asm__("__Z19render_thunk_49d880v");
};
struct Self : G1DImp {
    int cls7_helper_42dbb0(int u);
};
int Self::cls7_helper_42dbb0(int u)
{
    R *o = (*(R * *)&((ImpSet *)this)->o[0]);
    if (o && ((((ImpSet *)this)->w20) & 0xc)) {
        o->a();
        if ((*(R * *)&((ImpSet *)this)->o[0])->fc == 0) {
            unsigned f = (((ImpSet *)this)->w20);
            if (f & 1) {
                f |= 2;
                lom_cst(8, &((((ImpSet *)this)->w20)),  (f));
                fx_set_free();
                return 1;
            }
        }
    }
    o = (*(R * *)&((ImpSet *)this)->o[1]);
    if (o && ((((ImpSet *)this)->w20) & 0xc))
        o->a();
    o = (*(R * *)&((ImpSet *)this)->o[2]);
    if (o && ((((ImpSet *)this)->w20) & 0xc)) {
        o->a();
        if ((*(R * *)&((ImpSet *)this)->o[2])->fc == 0) {
            unsigned f = (((ImpSet *)this)->w20);
            if (f & 1) {
                f |= 2;
                lom_cst(8, &((((ImpSet *)this)->w20)),  (f));
                fx_set_free();
                return 1;
            }
        }
    }
    o = (*(R * *)&((ImpSet *)this)->o[3]);
    if (o && ((((ImpSet *)this)->w20) & 0xc))
        o->a();
    return 1;
}
