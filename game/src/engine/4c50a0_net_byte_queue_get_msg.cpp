#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/direct.h"
int G9Cq::net_byte_queue_get_msg(char *p, int *n)
{
    int len;
    int r;
    EnterCriticalSection(cs);
    int h = a;
    if (h == b) {
        r = 0;
        *n = r;
    } else {
        net_byte_queue_read_raw((char *)&len, 4);
        if (p == 0) {
            a = h;
            *n = len;
            r = 1;
        } else if (len > *n) {
            a = h;
            *n = len;
            r = 0;
        } else {
            *n = len;
            net_byte_queue_read_raw(p, len);
            r = 1;
        }
    }
    LeaveCriticalSection(cs);
    return r;
}
