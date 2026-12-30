#include "../../include/lom/unit.h"
#include "../../include/lom/game/video/events_video.h"
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/app_obj.h"
struct __attribute__((aligned(8))) D2Or : AppObj {
    void map_view_set_scroll_limit_pixels(int a, int b);
};
void D2Or::map_view_set_scroll_limit_pixels(int a, int b)
{
    if (a == 0) {
        field_22ef0 = 0;
        return;
    }
    int t = (a - 640) >> 1;
    field_22ee8 = t;
    int u = (b - 384) >> 1;
    field_22ee0 = -t;
    field_22ee4 = -u;
    field_22eec = u;
    field_22ef0 = 1;
}
