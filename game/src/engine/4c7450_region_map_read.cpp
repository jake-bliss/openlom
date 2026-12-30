#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
struct G9Oq {
    char p[LOM_SZ(0x19c, 424)];
    G9Oq() __asm__("__lom_thisret___ZN4G9Ob7f4c5200Ev");
    ~G9Oq() __asm__("__lom_thisret___ZN4G9Ob7f4c5210Ev");
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
};
struct G9Tq {
    char *a0;
    int a4; int  a8; int  ac;
    char lom_gap_0[4]; char pad[0x1ac - 0x10];
    char lom_gap_1[12]; G9Oq *arr;
    int cnt;
    char lom_gap_2[4]; char pad2[0x1bc - 0x1b4];
    char lom_gap_3[8]; char cs[0x18];
    int region_map_alloc(int w, int h) __asm__("__ZN4G9Tm16region_map_allocEii");
    int region_map_read(int *fp);
};
int G9Tq::region_map_read(int *fp)
{
    char *c = cs;
    EnterCriticalSection(c);
    int a, b, n;
    int r;
    r = 1;
    f5397f0(&a, 4, 1, fp);
    f5397f0(&b, 4, 1, fp);
    if (a * b != 0) {
        if (!region_map_alloc(a, b)) {
            r = 0;
            goto done;
        }
        f5397f0(a0, ac * 6, 1, fp);
    }
    f5397f0(&n, 4, 1, fp);
    if (n < 1) {
        r = 0;
    } else {
        if (arr != 0 && cnt != n) {
            if (arr)
                delete[] arr;
            arr = 0;
        }
        if (arr == 0) {
            arr = new G9Oq[n];
            if (arr == 0) {
                r = 0;
                goto done;
            }
        }
        cnt = n;
        if (n != 0) {
            for (int i = 0; i < cnt; i++)
                ((G9Ob *)&arr[i])->map_region_read(fp);
        }
        ((G9Ob *)((char *)this + (24)))->map_region_read(fp);
    }
done:
    LeaveCriticalSection(c);
    return r;
}
