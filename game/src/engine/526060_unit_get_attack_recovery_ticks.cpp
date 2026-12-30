#include "../../include/lom/unit.h"
#ifdef __LP64__
struct Sl526 {
    int unit_get_attack_recovery_ticks();
    int unit_get_attr_total(int, int *) __asm__("__ZN5G12Sl19unit_get_attr_totalElPi");
};
int Sl526::unit_get_attack_recovery_ticks()
{
    int r = 0;
    unit_get_attr_total(0x33, &r);
    return r;
}
#else
int __stdcall unit_get_attr_total(int, int *);
int unit_get_attack_recovery_ticks()
{
    int r = 0;
    unit_get_attr_total(0x33, &r);
    return r;
}
#endif
