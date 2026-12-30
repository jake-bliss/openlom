#include "../../include/lom/unit.h"
#include "../../include/lom/game/video/events_video.h"
#include "../../include/lom/lp64.h"
struct D2PO {
#ifdef __LP64__
    void *f4fbf20(int, lom_iptr) __asm__("__ZN5G10Fm11find_4fbf20EiP5G10Ey");
#else
    int f4fbf20(int, int);
#endif
};
struct __attribute__((aligned(8))) D2PP {
    char pad[0x1c];
    char lom_gap_0[12]; D2PO o;
};
struct D2Ps {
    D2PP *map_get() __asm__("__ZN4G9Ct7map_getEv");
#ifdef __LP64__
    void *post_cmd_51bd40(int x, lom_iptr y);
#else
    void post_cmd_51bd40(int x, int y);
#endif
};
#ifdef __LP64__
void *D2Ps::post_cmd_51bd40(int x, lom_iptr y)
{
    return map_get()->o.f4fbf20(x, y);
}
#else
void D2Ps::post_cmd_51bd40(int x, int y)
{
    map_get()->o.f4fbf20(x, y);
}
#endif
