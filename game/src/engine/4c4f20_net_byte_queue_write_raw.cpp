#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
void G9Cq::net_byte_queue_write_raw(char *p, int n)
{
    int k = c - b;
    if (n < k)
        k = n;
    memcpy(buf + b, p, k);
    b = b + k;
    if (b >= c)
        b = 0;
    if (k < n) {
        int r = n - k;
        memcpy(buf + b, p + k, r);
        b = b + r;
    }
}
