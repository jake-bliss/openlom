#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#ifdef __LP64__
struct Sp60 {
    void tsprite_load(void *);
};
#endif
struct T50dd70 {
    virtual void vp_();
    char p[0x18];
    char lom_gap_0[24]; int f1c;
    void a(int);
};
struct Cls50 : T50dd70 {
    virtual int vslot9(void *x);
};
struct M50dd70 : Map {
    void m(T50dd70 *, int) __asm__("__ZN3Map13insert_entityEP6Entityi");
};
int Cls50::vslot9(void *x)
{
#ifdef __LP64__
    ((Sp60 *)this)->tsprite_load(x);
#else
    a((int)x);
#endif
    ((M50dd70 *)&g_state.map)->m(this, f1c);
    return 1;
}

__asm__(".weak_definition __ZTV5Cls50");
