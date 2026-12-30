#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#ifdef __LP64__
extern "C" int *lom_path_pts(const void *path);
#endif
struct __attribute__((aligned(8))) Pair2 {
    int a; char lom_gap_0[4]; int  b;
};
struct __attribute__((aligned(8))) Iter4074b0 {
    char cur;
    char lim;
    short pad;
    Pair2 items[1];
    int army_path_next_point(Pair2 *out);
};
int Iter4074b0::army_path_next_point(Pair2 *out)
{
    if (cur + 1 >= lim) {
        lom_cst(8, &(out->a),  (-1));
        lom_cst(8, &(out->b),  (-1));
        return 0;
    }
    cur++;
#ifdef __LP64__
    const int *p = lom_path_pts(this);
    lom_cst(8, &(out->a),  ((LOM_UNSHIFTED("src/eng/4074b0_army_path_next_point.cpp:25: []: rows of 8 bytes over an object of unknown layout"), p[cur * 2])));
    lom_cst(8, &(out->b),  ((LOM_UNSHIFTED("src/eng/4074b0_army_path_next_point.cpp:26: []: rows of 8 bytes over an object of unknown layout"), p[cur * 2 + 1])));
#else
    out->a = items[cur].a;
    out->b = items[cur].b;
#endif
    return 1;
}
