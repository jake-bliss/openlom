#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g4cgfx.h"
struct G3JDesc {
    int dwSize;
    int pad[8];
    void *lpSurface;
    int pad3[0x6c / 4 - 10];
};
struct G3JSurf {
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
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual int __stdcall lock(void *rect, G3JDesc *d, int flags, int ev);
};
struct G3JSurf2 {
    virtual void w0();
    virtual void w1();
    virtual void w2();
    virtual void w3();
    virtual void w4();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();
    virtual void w15();
    virtual void w16();
    virtual void w17();
    virtual void w18();
    virtual void w19();
    virtual void w20();
    virtual void w21();
    virtual void w22();
    virtual void w23();
    virtual void w24();
    virtual void w25();
    virtual void w26();
    virtual void w27();
    virtual void w28();
    virtual void w29();
    virtual void w30();
    virtual void w31();
    virtual int __stdcall unlock(void *p);
};
struct G3JSub {
    virtual void s0();
    virtual void s1(int a);
};
extern G3JSurf *g_585174;
struct G3JDd {
    int surface_lock_clear_46a050(int a);
};
int G3JDd::surface_lock_clear_46a050(int a)
{
    if (PF(this, int, 184584) == 0 && PF(this, int, 143800) != 0 && 0 < PF(this, int, 184704)) {
        G3JDesc d;
        d.dwSize = 0x6c;
        int r = g_585174->lock(0, &d, 1, 0);
        if (r == 0x887601c2) {
            ((G4CGfx &)g_584ae8).display_restore_primary();
            r = g_585174->lock(0, &d, 1, 0);
        }
        if (r != 0)
            return 0;
        if (a == 0)
            memset(d.lpSurface, 0, (PF(this, int, 12500) + 0xc0) * (PF(this, int, 12496) + 0x140) * 4);
#ifdef __LP64__
        ((G3JSurf2 *)g_585174)->unlock(d.lpSurface);
#else
        PF(this, G3JSurf2 *, 0x68c)->unlock(d.lpSurface);
#endif
        ((G3JSub *)((char *)this + (12000)))->s1(a);
    }
    return 1;
}
