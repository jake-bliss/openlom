#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct D2Cu {
    int net_local_computer_id() __asm__("__ZN3G8N21net_local_computer_idEv");
};
struct D2Gn {
    char p00[0x232a4];
    char lom_gap_0[1428]; int cur;
    int slot[8][0x100];
    char pad[0x4d39c - 0x232a8 - 0x2000];
    char lom_gap_1[25792]; D2Cu *cu;
    int f52cdb0(int sel) __asm__("__ZN4D2Gm7sel_setEi");
    int sel_player(int pl, int force);
};
int D2Gn::sel_player(int pl, int force)
{
    char *rec;
    int ref;
    int i;
    int *p;
    int want;
    int j;
    unsigned char *q;
    if (pl < 0 || pl >= 0x10)
        rec = 0;
    else
        rec = (char *)this + ((lom_ix(pl * 0x1d84) - 0) / 7556 * 8384 + 0) + (187176);
    ref = *(int *)(rec + (5924));
    i = 0;
    p = (int *)((char *)this + (145468));
    do {
        if (*p == pl)
            goto out1;
        i++;
        p += 0x100;
    } while (i < 8);
out1:
    if (i >= 8)
        return 0;
    if (cu == 0)
        want = 1;
    else
        want = cu->net_local_computer_id();
    if (ref == want && (*(unsigned char *)(rec + (5920)) & 2) == 0) {
        if (force == 0 && i == cur)
            return 1;
        return f52cdb0(i);
    }
    j = -1;
    do {
        if (cu == 0)
            ref = 1;
        else
            ref = cu->net_local_computer_id();
        j++;
        if (-1 < j && j < 0x10) {
            q = (unsigned char *)this + ((lom_ix(j * 0x1d84) - 0) / 7556 * 8384 + 0) + (193096);
            do {
                if (*(int *)(q + 4) == ref && (*q & 2) == 0)
                    goto found;
                j++;
                q += (8384);
            } while (j < 0x10);
        }
        j = -1;
    found:
        if (j < 0)
            return 0;
        i = 0;
        p = (int *)((char *)this + (145468));
        do {
            if (*p == j) {
                if (force == 0 && i == cur)
                    return 1;
                return f52cdb0(i);
            }
            i++;
            p += 0x100;
        } while (i < 8);
    } while (1);
}
