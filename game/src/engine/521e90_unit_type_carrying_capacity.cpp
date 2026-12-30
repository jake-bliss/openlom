#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) P521e90 {
    char p[0x138];
    char lom_gap_0[92]; int f138;
};
struct T521e90 {
    P521e90 *g() __asm__("__ZN5G11Id20unit_type_get_recordEv");
    int unit_type_carrying_capacity();
};
int T521e90::unit_type_carrying_capacity()
{
    P521e90 *p = g();
    if (p == 0)
        return 0;
    return p->f138;
}
