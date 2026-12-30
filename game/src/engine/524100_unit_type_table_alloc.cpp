#include "../../include/lom/unit.h"
extern char eng_dbg_file[];
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
struct __attribute__((aligned(8))) G12Rec {
    char p00[1000];
    G12Rec() __asm__("__lom_thisret___ZN4D2Rc8rec_initEv");
    ~G12Rec() __asm__("__lom_thisret___Z18static_dtor_529820v");
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
char lom_gap_0[104]; };
struct G12Pool {
    int cap;
    int cnt;
    G12Rec *arr;
    void unit_type_table_free();
    int unit_type_table_alloc(int n);
};
struct G12VL {
    void f4d61b0(void *p) __asm__("__ZN9PairTable4initEPK9PairEntry");
};
extern G12VL g_5d2f10;
struct G12Ft {
    int off, type;
};
extern G12Ft g_5d3350[];
int G12Pool::unit_type_table_alloc(int n)
{
    g_5d2f10.f4d61b0(g_5d3350);
    if (n < 1)
        return 0;
    unit_type_table_free();
    arr = new G12Rec[n];
    if (arr == 0)
        return 0;
    cap = n;
    cnt = 0;
    return 1;
}
