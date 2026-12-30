#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) P522820 {
    char p[0x11c];
    char lom_gap_0[92]; int f11c;
};
struct T522820 {
    P522820 *g() __asm__("__ZN5G11Id20unit_type_get_recordEv");
    int obj_522820();
};
int T522820::obj_522820()
{
    P522820 *p = g();
    if (p == 0)
        return 10;
    return p->f11c;
}
