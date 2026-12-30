#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
void J1Obj4718b0::cursor_set_visible(int on)
{
    if (on)
        f178 &= ~1u;
    else
        f178 |= 1u;
    cursor_redraw();
}
