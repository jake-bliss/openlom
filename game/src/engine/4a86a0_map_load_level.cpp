#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_tableb9call.h"
extern char str_fopen_rb[];
extern int save_version;
void *__cdecl f539610(void *, char *);
struct Q4a86a0 {
    void *m(int, int) __asm__("__lom_abi_18f62d0dd8");
};
extern Q4a86a0 g_5cd358;
struct __attribute__((aligned(8))) T4a86a0 {
    char p[0x1c];
    char lom_gap_0[12]; TableB9Call r;
    int map_load_level(int x);
};
int T4a86a0::map_load_level(int x)
{
    void *n = g_5cd358.m(0x44, x);
    void *s = f539610(n, str_fopen_rb);
    if (s == 0)
        return 0;
    *(int *)&g_state = save_version;
    r.load_c(s, 1);
    eng_free(s);
    return 1;
}
