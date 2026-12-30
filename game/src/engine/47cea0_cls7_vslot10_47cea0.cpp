#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
struct Cls {
    ~Cls(); virtual void scalar_dtor_slot(unsigned) __asm__("__ZN7T47e99020follower_scalar_dtorEj");
    int read(void *fp) __asm__("__ZN7T47cdd020follower_load_fieldsEPv");
};
struct Cls7 : Cls {
    virtual int vslot10(lom_iptr fp);
};
int Cls7::vslot10(lom_iptr fp)
{
    read((void *)fp);
    if (this != 0)
        lom_delete(this);
    return 1;
}

__asm__(".weak_definition __ZTV4Cls7");
