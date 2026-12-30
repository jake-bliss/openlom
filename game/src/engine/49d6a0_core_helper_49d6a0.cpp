#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Bm {
    unsigned char *data;
#ifdef __LP64__
    int u1, lom_s1, u2, lom_s2, stride, lom_s3;
    void *u4;
    unsigned flags, lom_s5;
    int u6, lom_s6;
    void *u7;
#else
    int u1, u2;
    int stride;
    int u4;
    unsigned flags;
    int u6, u7;
#endif
    Bm(void *, void *, void *) __asm__("__ZN4G6PlC1EP5G6DdsP4G6O2P4G6O3");
    ~Bm() __asm__("__lom_thisret___ZN4G6Pl7f495590Ev");
};
extern int surface_memory_bytes, g_58364c;
struct Self : Entity {
    int core_helper_49d6a0(int x, int y);
};
int Self::core_helper_49d6a0(int x, int y)
{
    if (PF(this, char *, 56) != 0) {
        int *p = imp_player_get_surface();
        if (p != 0 && x >= 0 && y >= 0) {
            char *h = PF(this, char *, 56);
            if (x < (int)PF(h, unsigned short, 2) && y < (int)PF(h, unsigned short, 4)) {
                Bm b(p, PF(this, void *, 120), h);
                unsigned hh = (*(unsigned short *)((char *)(PF(this, char *, 56)) + (4)));
                unsigned w = (*(unsigned short *)((char *)(PF(this, char *, 56)) + (2)));
                g_58364c += 0x14;
                unsigned r;
                if ((b.flags & 4) != 0) {
                    if (x < (int)w && y < (int)hh)
                        w = ((unsigned short *)b.data)[(b.stride >> 1) * y + x];
                    else
                        w = 0xffffffff;
                    r = w;
                } else if (x < (int)w && y < (int)hh) {
                    r = b.data[b.stride * y + x];
                } else {
                    r = 0xffffffff;
                }
                g_58364c -= 0x14;
                surface_memory_bytes -= 0x20;
                return r;
            }
        }
    }
    return -1;
}
