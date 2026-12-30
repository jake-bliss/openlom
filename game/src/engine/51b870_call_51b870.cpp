#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_g9tmcall.h"
#ifdef __LP64__
G9TmCall *g11_4c6fb0() __asm__("__ZN4G9Ob14region_map_getEv");
void *__stdcall call_51b870(int x)
{
    return g11_4c6fb0()->region_map_get_region(x);
}
#else
struct G9TmCall { int region_map_get_region(int); };
G9TmCall *g11_4c6fb0();
int __stdcall call_51b870(int x)
{
    return g11_4c6fb0()->region_map_get_region(x);
}
#endif
