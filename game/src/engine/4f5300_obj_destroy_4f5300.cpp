#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern char str_storm_h_path_newerstorm[];
struct G10Vo {
    virtual void *v0(int f);
};
struct G10Bx {
    int p0;
    char lom_gap_0[4]; int p4;
    void *p8;
};
struct G10Ds {
    char p[0x114];
    G10Vo *o;
    G10Bx *b;
    void obj_destroy_4f5300();
};
void G10Ds::obj_destroy_4f5300()
{
    if (o != 0)
        o->v0(3);
    G10Bx *x = b;
    if (x != 0) {
        if (x->p8 != 0)
            eng_dbg_free(x->p8, str_storm_h_path_newerstorm, 0x3f6, 0);
        eng_dbg_free(x, str_storm_h_path_newerstorm, 0x3eb, 0);
    }
}
