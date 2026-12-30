#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
char *G7Lv::net_option_at(char idx)
{
#ifdef __LP64__
    { volatile char idxv = idx; idx = idxv; }
#endif
    g_583ac5 = 0;
    g_583ac6 = 100;
    g_583ac4 = 0x32;
    char *r = &g_583ac4;
    switch (idx) {
    case 0:
        return (char *)this;
    case 1:
        return (char *)this + 5;
    case 2:
        return (char *)this + 10;
    case 3:
        return (char *)this + 0xf;
    case 4:
        return (char *)this + 0x14;
    case 5:
        return (char *)this + 0x19;
    case 6:
        return (char *)this + 0x1e;
    case 7:
        return (char *)this + 0x23;
    case 8:
        return (char *)this + 0x28;
    case 9:
        r = (char *)this + 0x2d;
    }
    return r;
}
