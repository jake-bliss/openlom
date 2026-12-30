#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
#define PROG_AB ScriptValue sv
#else
#define PROG_AB int a, b
#endif
extern char g_5aa1cc[];
struct G5Prog2 { PROG_AB; int cap, pos, mode; void progress_bar_close(); void f4876b0() __asm__("__ZN7G5Prog519progress_bar_finishEv"); };
void G5Prog2::progress_bar_close()
{
    if (mode == 1)
        f4876b0();
    *(void **)&g_5aa1cc = 0;
}
