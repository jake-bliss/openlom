#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/net/message_buffer.h"
#include "../../include/lom/lp64.h"
void G2BNet::ai_add_closest_army_request(lom_iptr e, int p2, int p3, int p4, int p5, int p6)
{
    G2BMsg m;
    m.a[2] = 0;
    m.a[3] = 1;
    m.a[0] = lom_cld(8, &(*(int *)(e + (144))));
    m.a[1] = lom_cld(8, &(*(int *)(e + (80))));
    m.a[5] = p4;
    m.a[4] = p3;
    m.a[7] = p6;
    m.a[6] = p5;
    m.a[8] = p2;
    net_byte_queue_put_msg(&m, 0x24);
}
