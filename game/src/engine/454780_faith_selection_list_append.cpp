extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G2rRec {
    int w[14];
char lom_gap_0[40]; };
struct G2rRecArr {
    int cap;
    int n;
    G2rRec *a;
    int faith_selection_list_append(G2rRec *r);
};
int G2rRecArr::faith_selection_list_append(G2rRec *r)
{
    if (a == 0)
        return -1;
    if (n >= cap)
        return -1;
    a[n] = *r;
    return ++n;
}
