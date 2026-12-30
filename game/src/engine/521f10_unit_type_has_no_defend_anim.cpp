#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) P521f10 {
    char p[0x14];
    char lom_gap_0[20]; unsigned f14;
};
struct T521f10 {
    P521f10 *g() __asm__("__ZN5G11Id20unit_type_get_recordEv");
    unsigned unit_type_has_no_defend_anim();
};
unsigned T521f10::unit_type_has_no_defend_anim()
{
    P521f10 *p = g();
    if (p == 0)
        return 0;
    return (p->f14 >> 24) & 1;
}
