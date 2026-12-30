#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern char str_storm_h_path_newerstorm[];
struct __attribute__((aligned(8))) D1Nw {
    int f0; int  f4; int  f8; int  fc;
    char p10[0x11c - 0x10];
    void f4f5440() __asm__("__ZN5E3Snd20snd_init_pool_4f5440Ev");
    D1Nw()
    {
        f4f5440();
        f0 = 0;
        f4 = 0;
        f8 = 0x27f;
        fc = 0x1dc;
    }
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, str_storm_h_path_newerstorm, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
char lom_gap_0[12]; };
#include "../../include/lom/lp64.h"
void __cdecl f4f5350(lom_iptr, lom_iptr) __asm__("__Z18set_globals_4f5350ll");
int __cdecl new_obj(D1Nw **out, lom_iptr a, lom_iptr b)
{
    *out = new D1Nw;
    f4f5350(a, b);
    return 0;
}
