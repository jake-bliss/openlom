#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/direct.h"
int G9Ni::net_sigs_receive_tcp(char *buf, int n, int *out)
{
    *buf = 0;
    *out = 0;
    if (p34 != 0 && p34() == 0) {
        int cnt = net_sigs_player_count();
        int k = 0;
        if (cnt >= 0) {
            int len;
        top:
            len = p38(buf, n, k);
            if (len <= 0) {
                k++;
                if (k <= cnt)
                    goto top;
                return 0;
            }
            if (n < len) {
                DebugBreak();
                return 0;
            }
            int got = p3c(buf, len, k);
            if (got <= 0) {
                DebugBreak();
                return 0;
            }
            *out = k;
            return got;
        }
    }
    return 0;
}
