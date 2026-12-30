#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
void J1Obj471340::f471340(J1Rect r)
{
    f20 = 0;
    if (!f24)
        return;
    {
        J1Lock lk(f24);
        f28 = r.l;
        f2c = r.t;
        f30 = r.r - r.l + 1;
        f34 = r.b - r.t + 1;
        if (r.l < 0) {
            f28 = 0;
            f30 += r.l;
        }
        if (r.t < 0) {
            f2c = 0;
            f34 += r.t;
        }
        J1Tmp14 tmp(&lk, f28, f2c, f30, f34);
        tmp.doodad_clamp_rect();
        f30 = tmp.d;
        f34 = tmp.e;
        if (tmp.d >= 1 && tmp.e >= 1) {
            if (f4 < tmp.d || f8 < tmp.e)
                surface_allocate(tmp.d, tmp.e, ((unsigned)((Surf *)&lk)->flags >> 2) & 1);
            if (f0) {
                f495db0(&tmp, 0, 0);
                f20 = 1;
            }
        }
    }
}
