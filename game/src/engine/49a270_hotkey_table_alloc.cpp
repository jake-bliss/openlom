#include "../../include/lom/unit.h"
extern char eng_dbg_file[];
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
struct __attribute__((aligned(8))) G6Hk {
    int k; char lom_gap_0[4]; int  a; char lom_gap_1[4]; int  b;
    G6Hk();
    ~G6Hk() __asm__("__lom_thisret___Z7op_noopP10GameScript");
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
};
struct G6Tab {
    int n, cur;
    G6Hk *v;
    int fl;
    void hotkey_table_free();
    int hotkey_table_alloc(int cnt);
};
int G6Tab::hotkey_table_alloc(int cnt)
{
    if (cnt < 1)
        return 0;
    hotkey_table_free();
    v = new G6Hk[cnt];
    if (v == 0)
        return 0;
    n = cnt;
    cur = 0;
    return 1;
}
