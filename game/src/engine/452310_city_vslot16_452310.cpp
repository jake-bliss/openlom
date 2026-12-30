#define LOM_BIND_0 __asm__("__ZN7T452c2016city_scalar_dtorEj")
#define LOM_BIND_1 __asm__("__ZN4City6vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN7Holder66vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN4City6vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN4City6vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN4City6vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN4City6vslot7Ev")
#define LOM_BIND_8 __asm__("__ZN4City6vslot8EPv")
#define LOM_BIND_9 __asm__("__ZN4City6vslot9EPv")
#define LOM_BIND_10 __asm__("__ZN7Holder67vslot10El")
#define LOM_BIND_11 __asm__("__ZN4City7vslot11Ev")
#define LOM_BIND_12 __asm__("__ZN4City7vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN4City7vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN4City7vslot15Ev")
#define LOM_BIND_16 __asm__("__ZN7Holder67vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN7Holder67vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN4City7vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/bldg_unit.h"
struct Sub {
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
    virtual int v16(int *);
};
extern BldgUnit g_583440;
extern int g_583468, g_58345c, g_58348c;
int __cdecl h453190(void *, int *) __asm__("__Z12city_mod_sumP7G2dCityP5G2dV5");
struct Self : Entity {
    void m4fd4b0(int *) __asm__("__ZN7Holder67vslot16EPi");
};
struct City : Self {
    virtual int vslot16(int *out);
};
int City::vslot16(int *out)
{
    int buf[5];
    int r;
    m4fd4b0(out);
    g_583468 = -2;
    g_58345c = ( lom_cld ( 8 , & PF(this, int, 56 ) ));
    r = 0;
    char *p = (char *)this + (272);
    int n = 9;
    do {
        g_583440.bldg_tu_43bac0_2(p);
        g_58348c = LOM_LINKIDX(get_link());
        if (g_583440.vslot16_call_2(buf)) {
            for (int i = 0; i < 5; i++)
                out[i] += buf[i];
            r = 1;
        }
        p += (136);
        n--;
    } while (n != 0);
    Sub *s = PF(this, Sub *, 136);
    if (s != 0) {
        if (s->v16(buf)) {
            for (int i = 0; i < 5; i++)
                out[i] += buf[i];
            r = 1;
        }
    }
    if (h453190(this, buf)) {
        for (int i = 0; i < 5; i++)
            out[i] += buf[i];
        r = 1;
    }
    return r;
}

__asm__(".weak_definition __ZTV4City");
