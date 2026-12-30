#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/lp64.h"
struct G5CellP { void f489960() __asm__("__ZN7G5Cell3C1Ev"); };
struct G5PktC { lom_iptr packet_init(); };
lom_iptr G5PktC::packet_init()
{
    ((G5CellP *)((char *)this + 9))->f489960();
    *((char *)this + 6) = 0xff;
    *((char *)this + 8) = 0;
    *((char *)this + 4) = 0;
    return LOM_P2I(this);
}
