#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
struct T522840 {
    void g(char *, int *) __asm__("__ZN5G12Sl19unit_get_attr_totalElPi");
    int obj_522840(int a, char *b);
};
int T522840::obj_522840(int a, char *b)
{
    int r = 0;
#ifdef __LP64__
    g((char *)(lom_uptr)((unsigned)(lom_uptr)b + 0x4c), &r);
#else
    g(b + 0x4c, &r);
#endif
    return r;
}
