#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern "C" char *strcpy(char *, const char *);
#pragma intrinsic(strcpy)
struct T4511a0 : GameState {
    int net_handle_set_city_name(char *p);
};
int T4511a0::net_handle_set_city_name(char *p)
{
    Entity *e = find(*(int *)p, 3);
    if (e == 0)
        return 0;
    (LOM_UNSHIFTED("src/eng/4511a0_net_handle_set_city_name.cpp:12: []: object of unknown layout"), p[0x22]) = 0;
    strcpy((char *)e + (144), (LOM_UNSHIFTED("src/eng/4511a0_net_handle_set_city_name.cpp:13: +: object of unknown layout"), p + 4));
    return 1;
}
