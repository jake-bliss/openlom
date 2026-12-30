#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) P521ef0 {
    char p[0x14];
    char lom_gap_0[20]; unsigned f14;
};
struct T521ef0 {
    P521ef0 *g() __asm__("__ZN5G11Id20unit_type_get_recordEv");
    unsigned unit_type_can_combine();
};
unsigned T521ef0::unit_type_can_combine()
{
    P521ef0 *p = g();
    if (p == 0)
        return 0;
    return (~p->f14 >> 21) & 1;
}
