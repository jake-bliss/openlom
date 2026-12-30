#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int g_5a7ad8;
extern char g_5a7a5c[];
extern char *g_583734;
struct Spr {
    void draw(unsigned, unsigned, int, int, int) __asm__("__ZN4E2Ip15imp_draw_49cd80Ejjiii");
    void draw2(void *, unsigned, unsigned, int, int, int) __asm__("__ZN3Imp18cls9_helper_49e070EPS_iiiii");
};
struct Pr {
    void cp(Spr *) __asm__("__ZN7T49dae021core_set_frame_49dae0EP7S49dae0");
};
struct Q {
    char pad[0x4c];
    char lom_gap_0[60]; int lim;
    char lom_gap_1[4]; char pad2[4];
    char *tab;
};
struct Self {
    Q *q() __asm__("__ZN4G9Ct7map_getEv");
    int entity_draw(unsigned x, unsigned y, int m, Pr *pr);
};
int Self::entity_draw(unsigned x, unsigned y, int m, Pr *pr)
{
    char *self = (char *)this;
    if (lom_cld(8, &(PF(self, int, 88))) != 0 && m != 0) {
        int k = m;
        if (m < 0) {
            int idx = PF(self, int, 56);
#ifdef __LP64__
            k = (int)((Cell *)q()->tab)[idx].vis;
#else
            k = (int)*(short *)(q()->tab + 2 + idx * 8);
#endif
            if (k > q()->lim) {
                lom_cst(8, &(PF(self, int, 40)),  (1000));
                return 0;
            }
            k = (k <= 0) + 1;
        }
        if (k == 1) {
            m = 8;
            if (PF(self, unsigned char, 104) & 4)
                PF(self, unsigned char, 104) |= 2;
        } else if (k == 2) {
            if (PF(self, unsigned char, 104) & 8)
                PF(self, unsigned char, 104) |= 2;
            m = 4;
        } else {
            m = 0;
        }
        char *sv = g_583734;
        if (g_5a7ad8 == 2 && (PF(self, unsigned char, 104) & 2) == 0 && PF(self, unsigned, 40) == x && PF(self, unsigned, 48) == y)
            g_583734 = g_5a7a5c;
        else
            g_583734 = 0;
        if (pr == 0) {
            PF(self, Spr *, 88)->draw(x, y, PF(self, int, 112), 1, k);
        } else {
            pr->cp(PF(self, Spr *, 88));
            PF(self, Spr *, 88)->draw2(pr, x, y, PF(self, int, 112), 1, 0);
        }
        g_583734 = sv;
        lom_cst(8, &(PF(self, unsigned, 40)),  (x));
        PF(self, unsigned char, 104) = (PF(self, unsigned char, 104) & 0xfd) | (unsigned char)m;
        lom_cst(8, &(PF(self, unsigned, 48)),  (y));
        return 1;
    }
    lom_cst(8, &(PF(self, int, 40)),  (1000));
    PF(self, unsigned char, 104) &= 0xf1;
    return 0;
}
