#include "../../include/lom/unit.h"
extern char eng_dbg_file[];
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
struct __attribute__((aligned(8))) G5E12 {
    int a; char lom_gap_0[4]; int  b; char lom_gap_1[4]; int  c;
    G5E12() __asm__("__ZN6G5SlotC1Ev");
    ~G5E12() __asm__("__lom_thisret___Z7op_noopP10GameScript");
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
};
struct G5Arr {
    int cap;
    int cnt;
    G5E12 *p;
    void hotkey_table_free() __asm__("__ZN5G6Tab17hotkey_table_freeEv");
    int help_panels_allocate(int n);
};
int G5Arr::help_panels_allocate(int n)
{
    if (n < 1)
        return 0;
    hotkey_table_free();
    p = new G5E12[n];
    if (p == 0)
        return 0;
    cap = n;
    cnt = 0;
    return 1;
}
