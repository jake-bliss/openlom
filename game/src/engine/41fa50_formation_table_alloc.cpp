#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
void *__stdcall eng_dbg_alloc(int, const char *, int, int);
struct Arr {
    int (*p)[2];
    int n;
    int formation_table_alloc(int cnt);
    void a() __asm__("__ZN3Arr20formation_table_freeEv");
};
int Arr::formation_table_alloc(int cnt)
{
    if (cnt < 1)
        return 0;
    a();
    p = (int (*)[2])eng_dbg_alloc(cnt * 8, eng_dbg_file, 0x3fa, 0);
    if (p == 0)
        return 0;
    n = cnt;
    for (int i = 0; i < cnt; i++) {
        p[i][0] = 0;
        p[i][1] = 0;
    }
    return 1;
}
