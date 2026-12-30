#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/gsoff.h"
struct __attribute__((aligned(8))) G1DRec24 {
    int d[6];
char lom_gap_0[8]; };
struct __attribute__((aligned(8))) G1DS5 {
    char p[0x22a5c];
    G1DRec24 recs[20];
    int count;
    int army_add_artifact_to_won_list(G1DRec24 *r);
};
int G1DS5::army_add_artifact_to_won_list(G1DRec24 *r)
{
#ifdef __LP64__
    int &n = *(int *)((char *)this + lom_gsoff(0x22c3c));
    G1DRec24 *list = (G1DRec24 *)((char *)this + lom_gsoff(0x22a5c));
    if (n < 0x14) {
        list[n] = *r;
        n++;
        return 1;
    }
#else
    if (count < 0x14) {
        recs[count] = *r;
        count++;
        return 1;
    }
#endif
    return 0;
}
