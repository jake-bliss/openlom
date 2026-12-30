#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
int J1Sigs2::f470b20(int *id, int mode)
{
    int n = f2c8;
    int idx = -1;
    int i;
    int *q = &f394;
    if (n > 0) {
        int v = *id;
        for (i = 0; i < n; i++) {
            if (v == q[i]) {
                idx = i;
                break;
            }
        }
    }
    if (idx < 0)
        return 0;
    switch (mode) {
    case 0:
        return ((J1Pool492760 *)&imp_table)->graphic_get_doodad(a3cc[idx]);
    case 1:
        return ((J1Pool492760 *)&imp_table)->graphic_get_doodad(a3ec[idx]);
    default:
        return ((J1Pool492760 *)&imp_table)->graphic_get_doodad(a3ec[idx]);
    }
}
