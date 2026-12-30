#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#ifdef __LP64__
extern "C" int *lom_path_pts(const void *path);
#endif
struct __attribute__((aligned(8))) G1APath7 {
    char cur;
    char n;
    char p2[2];
    char lom_gap_0[4]; int pts[1];
    int army_path_current_point(int *out);
};
int G1APath7::army_path_current_point(int *out)
{
    char c = cur;
    if (c < n && c >= 0) {
#ifdef __LP64__
        const int *p = lom_path_pts(this);
        out[0] = (LOM_UNSHIFTED("src/eng/407500_army_path_current_point.cpp:18: []: rows of 8 bytes over an object of unknown layout"), p[c * 2]);
        out[1] = (LOM_UNSHIFTED("src/eng/407500_army_path_current_point.cpp:19: []: rows of 8 bytes over an object of unknown layout"), p[cur * 2 + 1]);
#else
        out[0] = pts[c * 2];
        out[1] = pts[cur * 2 + 1];
#endif
        return 1;
    }
    out[0] = -1;
    out[1] = -1;
    return 0;
}
