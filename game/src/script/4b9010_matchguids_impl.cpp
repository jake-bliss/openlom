#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c4.h"
extern "C" void *memset(void *, int, unsigned);
extern "C" int memcmp(const void *, const void *, unsigned) __asm__("_lom_crt_memcmp");
int W4c4Mg::f4b9010()
{
    int A[4], B[4];
    W4c4Gd t;
    int n, i, j, cnt = 0;
    n = network_session ? ((W4c4Ps *)network_session)->f100 : 0;
    if (n < 1) n = 1;
    if (n > 0) {
        memset(A, 0, n * 4);
        memset(B, 0, n * 4);
    }
    if (f54d) {
        for (i = 0; i < n; i++) {
            int found = 0;
            for (j = 1; j <= n; j++) {
                if (B[j - 1] == 0) {
                    ((W4c4Mg8 *)g_5cd358)->net_get_computer_guid(j, &t);
                    if (memcmp(&gd[i], &t, 16) == 0) {
                        B[j - 1]++;
                        found = 1;
                        A[i]++;
                        f482a20(i, j, 0);
                        break;
                    }
                }
            }
            if (!found) cnt++;
        }
    } else {
        cnt = n;
    }
    if (cnt != 0) {
        for (i = 0; i < n; i++) {
            if (A[i] == 0) {
                for (j = 1; j <= n; j++)
                    if (B[j - 1] == 0) break;
                if (j <= n) {
                    ((W4c4Mg8 *)g_5cd358)->net_get_computer_guid(j, &t);
                    gd[i] = t;
                    B[j - 1]++;
                    A[i]++;
                    f482a20(i, j, 0);
                }
            }
        }
    }
    return 1;
}
