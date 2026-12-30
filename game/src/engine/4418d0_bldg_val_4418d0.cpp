#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/lp64.h"
struct V {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int v14();
};
struct __attribute__((aligned(8))) R {
    char p[0x18];
    char lom_gap_0[24]; int f18;
};
struct G {
    R *a(int, int, int, int) __asm__("__ZN4Self14bldg_tu_43c360Eiiii");
};
extern G g_5cd310;
extern int g_5564f8[];
struct Self {
    virtual void vp_();
};
struct BldgC : Self {
    virtual int vslot14();
};
int BldgC::vslot14()
{
    R *r = g_5cd310.a(PF(this, short, 168), PF(this, short, 170), PF(this, int, 176), PF(this, int, 184));
    int v = PF(this, int, 176);
    if (v == 0xf && PF(this, int, 184) > 0)
        return g_5564f8[ ( ( lom_cm ( lom_offmap16146_v , lom_offmap16146_s , 16146 , 5596408 + lom_ix (PF(this, int, 184)) * 4 ) - 5598500 ) / 4 ) ];
    V *o = PF(this, V *, 144);
    if (!o) {
        if (v >= 9 && (v <= 10 || v == 12))
            return r->f18;
        return 0;
    }
    if (r) {
        int a = r->f18;
        if (o->v14() < a)
            return a;
        return PF(this, V *, 144)->v14();
    }
    return o->v14();
}

__asm__(".weak_definition __ZTV5BldgC");
