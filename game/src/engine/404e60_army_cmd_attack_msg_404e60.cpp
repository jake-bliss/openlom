#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#ifdef __LP64__
struct G1AHy : GameState {
    int army_cmd_attack_msg_404e60(int id, int loc);
};
int G1AHy::army_cmd_attack_msg_404e60(int id, int loc)
{
    G1AMsg m;
    m.d[6] = 0;
    Entity *e = find(id, 0);
    if (e == 0)
        return 0;
    m.d[0] = id;
    m.d[5] = loc;
    m.d[1] = -1;
    m.d[7] = -1;
    m.d[4] = lom_cld(8, &(e->location));
    m.d[2] = -1;
    m.d[8] = 0;
    return g_state.path_request_submit(&m, 2);
}
#else
struct G1AGs1 {
    void path_request_submit(void *m, int flags);
};
struct G1AHy : GameState {
    void army_cmd_attack_msg_404e60(int id, int loc);
};
void G1AHy::army_cmd_attack_msg_404e60(int id, int loc)
{
    G1AMsg m;
    m.d[6] = 0;
    Entity *e = find(id, 0);
    if (e == 0)
        return;
    m.d[0] = id;
    m.d[5] = loc;
    m.d[1] = -1;
    m.d[7] = -1;
    m.d[4] = e->location;
    m.d[2] = -1;
    m.d[8] = 0;
    ((G1AGs1 *)&g_state)->path_request_submit(&m, 2);
}
#endif
