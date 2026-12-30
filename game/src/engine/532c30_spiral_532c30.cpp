#include "../../include/lom/unit.h"
#include "../../include/lom/game/video/events_video.h"
struct __attribute__((aligned(8))) D2Sp : Map {
    int f4a51c0(int x, int y) __asm__("__ZN3Map9loc_indexEii");
    int f532820(int id, int a, int b, int c, int d) __asm__("__lom_abi_cc8a00dc36");
    int spiral_search(int **tab, int rings, int start, int arg);
};
int D2Sp::spiral_search(int **tab, int rings, int start, int arg)
{
    int dir = 0;
    int w = lw;
    int x = start % w;
    int cnt = 0;
    int best = 0x7ffffffe;
    int bestid = -1;
    int ring = 0;
    int y = start / w;
    int left = lh * w;
    int step = 1;
    if (left <= 0)
        return -1;
    do {
        int id = f4a51c0(x, y);
        int nstep = step;
        if (f532820(id, 0, start, 0, arg) != 0) {
            int v = (*tab)[id];
            if (v < best) {
                best = v;
                bestid = id;
            }
        }
        switch (dir) {
        case 0:
            ring++;
            if (rings < ring)
                return bestid;
            x++;
            dir = 1;
            nstep = step + 2;
            cnt = step;
            break;
        case 1:
            y++;
            if (--cnt == 0) {
                dir = 2;
                cnt = step - 1;
            }
            break;
        case 2:
            x--;
            if (--cnt == 0) {
                dir = 3;
                cnt = step - 1;
            }
            break;
        case 3:
            y--;
            if (--cnt == 0) {
                dir = 4;
                cnt = step - 1;
            }
            break;
        case 4:
            x++;
            if (--cnt == 0)
                dir = 0;
        }
        left--;
        step = nstep;
    } while (left > 0);
    return -1;
}
