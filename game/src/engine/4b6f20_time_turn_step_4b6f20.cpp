#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
struct G8Gm {
    char p[0x4b2c];
    G8Pl *pl;
    void f4b6f50(int) __asm__("__ZN1S1fEi$fa5c58ee");
    void time_turn_step_4b6f20();
};
void G8Gm::time_turn_step_4b6f20()
{
    f4b6f50(pl != 0 ? pl->net_local_computer_id() : 1);
}
