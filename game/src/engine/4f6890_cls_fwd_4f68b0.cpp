#include "../../include/lom/unit.h"
struct Cls {
    virtual void vp_();
    int impl(int a, int b, int c, int d) __asm__("__ZN4Self11entity_drawEjjiP2Pr");
};
struct Cls4 : Cls {
    virtual int vslot5(int a, int b, int c);
};
int Cls4::vslot5(int a, int b, int c)
{
    return impl(a, b, c, 0);
}

__asm__(".weak_definition __ZTV4Cls4");
