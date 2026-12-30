#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
struct G11O {
#ifdef __LP64__
    void *f4fbe60(lom_iptr, int) __asm__("__ZN5G10Fl26entity_table_next_of_classEP5G10Fei");
#else
    void f4fbe60(int, int);
#endif
};
struct __attribute__((aligned(8))) G11P { char pad[0x1c]; char lom_gap_0[12]; G11O o; };
G11P *g11_4c6fc0() __asm__("__ZN4G9Ct7map_getEv");
#ifdef __LP64__
void *__stdcall post_51bd20(lom_iptr x)
{
    G11O *p = &g11_4c6fc0()->o;
    return p->f4fbe60(x, 3);
}
#else
void __stdcall post_51bd20(int x)
{
    G11O *p = &g11_4c6fc0()->o;
    p->f4fbe60(x, 3);
}
#endif
