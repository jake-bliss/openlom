#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
void f484140(void) __asm__("__Z27send_start_game_seed_packetv");
struct G5GsL : GameState { void net_xfer_timeout_483cf0(); };
void G5GsL::net_xfer_timeout_483cf0()
{
    if (*(int *)((char *)&g_584ae8 + (1968)) != 0 && *(int *)((char *)this + 32200) != 0 && *(int *)((char *)this + 32204) == 0) {
        if (*(int *)((char *)this + 32208) == 0)
            f484140();
        net_xfer_clear_483cd0();
    }
}
