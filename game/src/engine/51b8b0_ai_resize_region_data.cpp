#include "../../include/lom/unit.h"
#include "../../include/lom/game/video/events_video.h"
void D2Rg::ai_resize_region_data()
{
    int n = region_map_get()->f1b0;
    if (n < 1)
        n = 1;
    if (cnt != n) {
        delete[] arr;
        arr = new D2El14[n];
        if (arr == 0) {
            g_584ae8.f5047d0("Can't allocate region_data!\r\n");
            cnt = 0;
        } else {
            cnt = n;
        }
        fb8 = -1;
        fbc = 0;
    }
}
