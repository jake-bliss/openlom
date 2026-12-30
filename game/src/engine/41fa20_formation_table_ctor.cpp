#include "../../include/lom/unit.h"
struct Arr {
    void *p;
    int n;
    Arr *formation_table_ctor();
    int a(int) __asm__("__ZN3Arr21formation_table_allocEi");
};
Arr *Arr::formation_table_ctor()
{
    p = 0;
    n = 0;
    a(0x78);
    return this;
}
