#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
extern char eng_dbg_file[];
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
struct G1CNodeC {
    int f00; int  f04; int  f08; int  f0c; int  f10;
    char lom_gap_0[4]; int c14; char lom_gap_1[4]; int  c18;
    char lom_gap_2[4]; int arr[10];
    int cnt;
    int f48;
    lom_iptr f4c;
    G1CNodeC();
    ~G1CNodeC();
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct G1CListC {
    G1CNodeC *head;
    G1CNodeC *pool;
    int mode;
    G1CNodeC *champion_brain_alloc();
};
G1CNodeC *G1CListC::champion_brain_alloc()
{
    G1CNodeC *n = pool;
    if (n == 0)
        return new G1CNodeC;
    pool = LOM_I2P(G1CNodeC *, n->f4c);
    return n;
}
