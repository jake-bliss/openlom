#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/net/message_buffer.h"
int G2BNet::ai_add_best_eta_attack_request(int a, int id, int c, unsigned d)
{
    void *p = map_entity_table.f4f6000(id);
    int z = 0;
    if (p == (void *)z)
        return 0;
    G2BMsg m;
    m.a[0] = a;
    m.a[4] = z;
    m.a[6] = z;
    m.a[1] = id;
    m.a[2] = c;
    m.a[3] = d & 0xffffff00;
    m.a[8] = -1;
    return net_byte_queue_put_msg(&m, 0x24);
}
