#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern void *g_584ac8;
extern unsigned g_584acc;
extern int g_584ad0;
extern char str_no_scratch_memory[];
extern char str_storm_h_path_newerstorm[];
void f4f58d0() __asm__("__Z16imp_free_scratchv");
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
#include "../../include/lom/direct.h"
struct G10Wh2 {
    int p0;
    unsigned short w;
    unsigned short h;
};
struct G10Bf2 {
#ifdef __LP64__
    char p[0x10];
#else
    char p[8];
#endif
    G10Wh2 *k8;
    int imp_record_reserve_scratch();
};
int G10Bf2::imp_record_reserve_scratch()
{
    g_584ad0++;
    unsigned n = k8->w * k8->h;
    if (g_584acc >= n)
        return g_584ac8 != 0;
    f4f58d0();
    g_584ac8 = eng_dbg_alloc(n, str_storm_h_path_newerstorm, 0x3fa, 0);
    if (g_584ac8 == 0) {
        OutputDebugStringA(str_no_scratch_memory);
        g_584acc = 0;
    } else
        g_584acc = n;
    return g_584ac8 != 0;
}
