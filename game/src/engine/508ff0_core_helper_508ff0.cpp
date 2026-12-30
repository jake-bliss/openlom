extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern char g_573740[];
extern char g_573764[];
extern char msg_out_of_memory[];
int S12Tab::go(int val, int idx, S12Vec8 *v)
{
    S12TabEnt rec;
    if (idx < 0 || idx >= lim) {
        g_584ae8.f5047d0(g_573740);
        return 0;
    }
    rec.idx = idx;
    rec.v = *v;
    int i;
    for (i = 0; i < n; i++) {
        S12TabEnt *e = &ents[i];
        if (e->idx == rec.idx) {
            int k;
            for (k = 0; k < 8; k++) {
                if (e->v.a[k] != rec.v.a[k])
                    break;
            }
            if (k == 8)
                break;
        }
    }
    if (i == n) {
        if (n >= cap) {
            g_584ae8.f5047d0(g_573764);
            return 0;
        }
        ents[i] = rec;
        ents[i].count = 1;
        ents[i].data = (int *)eng_dbg_alloc(4, eng_dbg_file, 0x3fa, 0);
        if (ents[i].data == 0) {
            g_584ae8.f5047d0(msg_out_of_memory);
            return 0;
        }
        ents[i].data[0] = val;
        n++;
        f0 = 0;
        return 1;
    }
    int *old = ents[i].data;
    ents[i].data = (int *)eng_dbg_alloc(ents[i].count * 4 + 4, eng_dbg_file, 0x3fa, 0);
    if (ents[i].data == 0) {
        g_584ae8.f5047d0(msg_out_of_memory);
        return 0;
    }
    int k;
    for (k = 0; k < ents[i].count; k++)
        ents[i].data[k] = old[k];
    ents[i].data[k] = val;
    ents[i].count++;
    if (old)
        eng_dbg_free(old, eng_dbg_file, 0x3f6, 0);
    f0 = 0;
    return 1;
}
