#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct E8 {
    int a;
    unsigned f;
};
struct S8 {
    short a;
    short b[3];
};
struct Sub {
    unsigned a(int, int) __asm__("__ZN1S1fEii$b37581ed");
    int b(int, int) __asm__("__ZN7T50963018core_helper_509630Eii");
};
struct Self : Entity {
    void map_update_move_flags_at_loc(int n);
    int c(int) __asm__("__ZN3Map10tile_flagsEi");
    int d(int) __asm__("__ZN5MapB316map_loc_has_siteEi");
};
#define FL (*LOM_LOCP(((Map *)this)->locs, n))
void Self::map_update_move_flags_at_loc(int n)
{
    int o = n * 8;
    FL = FL & 0xffe3ffff;
    FL = FL & 0xffffff;
    int k = c(n);
    Sub *s = (Sub *)((char *)this + (328));
    unsigned r = s->a(k, 0);
    if ((r & 2) != 0)
        return;
    unsigned f = FL;
    unsigned *p = &FL;
    if ((r & 1) != 0) {
        *p = f | 0x80000;
        if (PF(this, int, 12) != 0)
            goto done;
        k = 0;
        do {
            int q = s->b((int)*(short *)(PF(this, char *, 152) + o), k);
            unsigned w = s->a(q, 0);
            if ((w & 1) == 0) {
                unsigned *pp = &FL;
                *pp = *pp | (1 << (k + 0x18));
            }
            k = k + 1;
        } while (k < 8);
        unsigned g = FL;
        if ((g & 0xff000000) == 0)
            goto done;
        FL = g | 0x40000;
        if (d(n) == 0)
            goto done;
        p = &FL;
        f = FL & 0xfff7ffff;
    } else {
        f = f | 0x40000;
    }
    *p = f;
done:
    FL |= 0x100000;
}
