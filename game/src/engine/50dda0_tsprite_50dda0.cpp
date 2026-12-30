#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
struct T50dda0 {
    ~T50dda0(); virtual void scalar_dtor_slot(unsigned) __asm__("__ZN7T51139028tsprite_scalar_deleting_dtorEj");
    void a(int);
};
#ifdef __LP64__
struct Sp60 {
    void tsprite_load(void *);
};
#endif
struct Cls50 : T50dda0 {
    virtual int vslot10(lom_iptr x);
};
int Cls50::vslot10(lom_iptr x)
{
#ifdef __LP64__
    ((Sp60 *)this)->tsprite_load((void *)x);
#else
    a(x);
#endif
    lom_delete(this);
    return 1;
}

__asm__(".weak_definition __ZTV5Cls50");
