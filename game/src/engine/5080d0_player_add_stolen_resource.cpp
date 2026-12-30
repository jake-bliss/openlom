#include "../../include/lom/unit.h"
#ifdef __LP64__
extern "C" int *lom_player_grid(const void *player);
#define GRID lom_player_grid(this)
#else
#define GRID w
#endif
struct G11Gr2 {
    char p[0x68];
    int w[0x32 * 16];
    int player_add_stolen_resource(int row, int v, int col);
};
int G11Gr2::player_add_stolen_resource(int row, int v, int col)
{
    if (row >= 0 && row < 0x10 && col >= 0) {
        if (col <= 2) {
            GRID[col + row * 0x32] += v;
            return 1;
        }
        int i;
        for (i = 0; i < 0x32; i++) {
            if (GRID[i + row * 0x32] == -1)
                break;
        }
        if (i < 0x32) {
            GRID[i + row * 0x32] = v;
            return 1;
        }
    }
    return 0;
}
