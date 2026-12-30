#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
void G8Ent::army_execute_prisoners()
{
    ((G8Gst *)&g_5aa12c)->army_send_execute_prisoners(G2C(int, 80), G2C(int, 2376));
    G2C(int, 2376) = -1;
    f420630();
}
