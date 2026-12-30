#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_G5Prog6.h"
#ifdef __LP64__
#define PROG_AB ScriptValue sv
#else
#define PROG_AB int a, b
#endif
void f48a510(void) __asm__("__Z21send_heartbeat_packetv");
struct G5Prog4 : G5Prog6 { PROG_AB; int cap, pos, mode; void progress_bar_step(int v); };
void G5Prog4::progress_bar_step(int v)
{
    if (mode == 1) {
        int p = ((v * 0x19) / cap) * 4;
        if (p < 1)
            p = 1;
        else if (p > 99)
            p = 99;
        if (p > pos) {
            progress_bar_report_to_script(p);
            pos = p;
            if (*(int *)((char *)&g_584ae8 + (1968)) != 0)
                f48a510();
        }
    }
}
