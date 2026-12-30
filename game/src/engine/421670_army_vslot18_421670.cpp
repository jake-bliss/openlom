#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
struct Q {
    int a(int *, int, int) __asm__("__ZN4Self24mount_sprites_union_rectEP2R4ii");
};
struct Self {
    virtual void vp_();
    int c(int *) __asm__("__ZN7Holder67vslot18EPi");
};
struct ArmyC : Self {
    virtual int vslot18(int *p);
};
int ArmyC::vslot18(int *p)
{
    int l[4];
    if (!c(p))
        return 0;
    if (((Q *)&PF(this, char, 2224))->a(l, PF(this, int, 40), PF(this, int, 48))) {
        int v = p[0];
        if (v >= l[0])
            v = l[0];
        p[0] = v;
        v = p[1];
        if (v >= l[1])
            v = l[1];
        p[1] = v;
        v = p[2];
        if (v < l[2])
            v = l[2];
        p[2] = v;
        v = p[3];
        if (v < l[3])
            v = l[3];
        p[3] = v;
    }
    return 1;
}

__asm__(".weak_definition __ZTV5ArmyC");
