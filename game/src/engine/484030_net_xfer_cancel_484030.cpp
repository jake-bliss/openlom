#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern char g_5cd358[];
struct G5XferE { void f4b7760(unsigned a, int b, int c) __asm__("__ZN10E2Gs4b776025net_set_transfer_progressEici"); };
int __stdcall net_xfer_cancel_484030(char *p)
{
    ((G5XferE *)&g_5cd358)->f4b7760((unsigned char)p[2], 0, 0);
    return 1;
}
