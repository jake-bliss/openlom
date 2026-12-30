#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
struct G7Sp : Map {
    int map_find_free_loc_spiral_in_region(int a, int b, unsigned c, unsigned d);
};
int G7Sp::map_find_free_loc_spiral_in_region(int a, int b, unsigned c, unsigned d)
{
    int s = map_midpoint_loc(a, b);
    int w = lw;
    int x = s % w;
    int y = s / w;
    int st = 0;
    int step = 1;
    int run = 0;
    int cnt = lh * w;
    if (cnt > 0) {
        do {
            int fl = c & 0x100000;
            int loc = loc_index(x, y);
            if ((fl != 0 || same_region(c, a, loc)) && same_region(d, b, loc) && lom_cld(8, (int *)((char *)locs + ((lom_ix(loc * 8) - 0) / 8 * 16 + 0))) == 0)
                return loc;
            switch (st) {
            case 0:
                step += 2;
                x++;
                run = step - 2;
                st = 1;
                break;
            case 1:
                y++;
                if (--run == 0) {
                    st = 2;
                    run = step - 1;
                }
                break;
            case 2:
                x--;
                if (--run == 0) {
                    st = 3;
                    run = step - 1;
                }
                break;
            case 3:
                y--;
                if (--run == 0) {
                    st = 4;
                    run = step - 1;
                }
                break;
            case 4:
                x++;
                if (--run == 0)
                    st = 0;
                break;
            }
        } while (--cnt > 0);
    }
    return -1;
}
