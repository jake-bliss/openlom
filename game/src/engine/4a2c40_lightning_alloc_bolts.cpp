#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
extern char eng_dbg_file[];
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
struct __attribute__((aligned(8))) G7El {
    char b[0x58];
    G7El() __asm__("__lom_thisret___ZN4G7El7f4a3080Ev");
    ~G7El() __asm__("__lom_thisret___Z7op_noopP10GameScript");
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(LOM_SZ32(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
char lom_gap_0[8]; };
struct G7Sl {
    int n0, n4, n8, nc, n10;
    int *p14;
    lom_iptr p18;
    void lightning_free_bolts();
    int lightning_alloc_bolts(int n);
};
struct __attribute__((aligned(8))) G7Cr {
    int a; char lom_gap_0[4]; int  b;
    void f4d61b0(void *p) __asm__("__ZN9PairTable4initEPK9PairEntry");
};
extern G7Cr lightning_field_table;
extern int lightning_field_defs;
int G7Sl::lightning_alloc_bolts(int n)
{
    lightning_field_table.f4d61b0(&lightning_field_defs);
    if (n < 1)
        return 0;
    lightning_free_bolts();
    G7El *p = new G7El[n];
    p18 = LOM_P2I(p);
    if (p == 0)
        return 0;
    n0 = n;
    n4 = 0;
    return 1;
}
