#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
extern "C" void *memcpy(void *, const void *, unsigned) __asm__("_lom_crt_memcpy");
#pragma intrinsic(memcpy)
#ifdef __LP64__
extern "C" int *lom_path_pts(const void *path);
#endif
struct __attribute__((aligned(8))) G1APath {
    char cur;
    char n;
    char p2[2];
    char lom_gap_0[4]; int pts[1];
    void army_path_set_points(const void *src, int n);
};
void G1APath::army_path_set_points(const void *src, int cnt)
{
    n = (char)cnt;
    cur = 0;
#ifdef __LP64__
    memcpy(lom_path_pts(this), src, cnt * 8);
#else
    memcpy(pts, src, cnt * 8);
#endif
}
