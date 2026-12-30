#include "../../include/lom/unit.h"
struct G { void h() __asm__("__ZN5G4CUi12tooltip_hideEv"); };
extern G g1;
extern int gflag, gz;
void op_disablemap()
{
    gflag = 1;
    g1.h();
    gz = 0;
}
