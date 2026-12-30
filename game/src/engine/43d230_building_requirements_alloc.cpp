#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Elem20 {
    char b[0x20];
    Elem20() __asm__("__lom_thisret___ZN4Bldg10add_579084Ev");
    ~Elem20() __asm__("__lom_thisret___Z15bldg_sub_579084v");
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
};
struct Pool20 {
    int count;
    int f4;
    Elem20 *arr;
    void clear() __asm__("__ZN4Self27building_requirements_clearEv");
    int building_requirements_alloc(int n);
};
int Pool20::building_requirements_alloc(int n)
{
    if (n < 1)
        return 0;
    clear();
    arr = new Elem20[n];
    if (arr == 0)
        return 0;
    count = n;
    f4 = 0;
    return 1;
}
