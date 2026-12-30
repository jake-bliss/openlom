#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
void J1Surf4717a0::tracked_surface_dtor()
{
    surface_memory_bytes -= 0x20;
    ((Surf *)this)->surface_free();
}
