#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_g4cclip.h"
#include "../../include/lom/types/c_g6sw.h"
struct Dc4b0460 : G4CClip {};
struct K4b0460 : G6Sw {};
struct T4b0460 {
    K4b0460 *f0, *f4, *f8;
    void cls7_helper_4b0460(Dc4b0460 *dc, int a, int b);
};
void T4b0460::cls7_helper_4b0460(Dc4b0460 *dc, int a, int b)
{
    Rect4 tmp;
    if (f0 != 0)
        dc->dirty_region_add_rect(*f0->sw_rect(&tmp, a, b));
    if (f4 != 0)
        dc->dirty_region_add_rect(*f4->sw_rect(&tmp, a, b));
    if (f8 != 0)
        dc->dirty_region_add_rect(*f8->sw_rect(&tmp, a, b));
}
