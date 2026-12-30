#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_G5Prog6.h"
#ifdef __LP64__
#define PROG_AB ScriptValue sv
#else
#define PROG_AB int a, b
#endif
struct G5Prog5 : G5Prog6 { PROG_AB; int cap, pos, mode; void progress_bar_finish(); };
void G5Prog5::progress_bar_finish()
{
    mode = 2;
    progress_bar_report_to_script(100);
}
