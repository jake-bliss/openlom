#include "../../include/lom/unit.h"
extern char eng_dbg_file[];
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
struct __attribute__((aligned(8))) G6Ev {
    int a; char lom_gap_0[4]; int  b;
};
struct __attribute__((aligned(8))) G6Sl {
    G6Ev e[20];
    int n;
    G6Sl();
    ~G6Sl();
    void formation_set_points(G6Ev *src, int cnt);
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct G6Sa {
    G6Sl *p[20];
    int n;
    int formation_set_add(G6Ev *src, int cnt);
};
int G6Sa::formation_set_add(G6Ev *src, int cnt)
{
    if (cnt == 0 || n >= 20)
        return -1;
    if (p[n] == 0)
        p[n] = new G6Sl;
    int k = n;
    p[n]->formation_set_points(src, cnt);
    n++;
    return k;
}
