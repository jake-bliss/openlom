#include "../../include/lom/unit.h"
#ifdef __LP64__
extern "C" int *lom_player_grid(const void *player);
#endif
struct G11Gr {
    int w[0x200];
    void player_init_stolen_resources();
};
void G11Gr::player_init_stolen_resources()
{
#ifdef __LP64__
    int *g = lom_player_grid(this);
    for (int k = 0; k < 16 * 50; k++)
        g[k] = k % 50 < 3 ? 0 : -1;
#else
    int j = 0x1a;
    do {
        int i = 0;
        do {
            if (i < 3)
                w[i + j] = 0;
            else
                w[i + j] = -1;
            i++;
        } while (i < 0x32);
        j += 0x32;
    } while (j < 0x33a);
#endif
}
