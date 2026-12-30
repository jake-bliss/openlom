#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) Elem58 {
    char b[0x58];
    Elem58() __asm__("__lom_thisret___ZN5BldgJ14bldg_tu_43be40Ev");
    ~Elem58() __asm__("__lom_thisret___Z16bldg_sub_579088bv");
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
char lom_gap_0[48]; };
struct RegB {
    void reg(int *c) __asm__("__ZN9PairTable4initEPK9PairEntry");
};
extern RegB g_578f60;
extern RegB g_579060;
extern int g_579090;
extern int g_579120;
struct Pool58 {
    int count;
    int f4;
    Elem58 *arr;
    void clear() __asm__("__ZN4Self24building_info_list_clearEv");
    int building_info_list_alloc(int n);
};
int Pool58::building_info_list_alloc(int n)
{
    g_578f60.reg(&g_579090);
    g_579060.reg(&g_579120);
    if (n < 1)
        return 0;
    clear();
    arr = new Elem58[n];
    if (arr == 0)
        return 0;
    count = n;
    f4 = 0;
    return 1;
}
