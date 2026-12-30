#include "../../include/lom/unit.h"
#include "../../include/lom/game/video/events_video.h"
#define D2CELL(i, j) (rows[i][(j) * 2 + 1] >> 16)
void D2Gr::map_view_get_light_level_range(int *mn, int *mx)
{
    *mn = 0xff;
    *mx = 0;
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            *mn = *mn < D2CELL(i, j) ? *mn : D2CELL(i, j);
            *mx = *mx >= D2CELL(i, j) ? *mx : D2CELL(i, j);
        }
    }
}
