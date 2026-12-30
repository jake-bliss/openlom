#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/direct.h"
extern "C" __declspec(dllimport) int __stdcall ShowWindow(void *, int);
extern void *g_584d54;
extern char str_minimize_and_continue[];
int dbg_hide_4ff890()
{
    OutputDebugStringA(str_minimize_and_continue);
    if (g_584d54 != 0)
        ShowWindow(g_584d54, 6);
    return 0;
}
