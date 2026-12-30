#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
int __cdecl g11_509260(const void *a, const void *b) __asm__("__Z22tileset_match_rule_cmpP5G11CmS0_");
struct G11Ix {
    int f0, n;
    int f8;
    lom_iptr recs;
    lom_iptr f10;
    int m;
    lom_iptr f18;
    lom_iptr first;
    lom_iptr cnt;
    void f509680() __asm__("__ZN6D5Pick16pick_best_509680Ev");
    void tileset_build_match_index();
};
void G11Ix::tileset_build_match_index()
{
    int i = 0;
    if (0 < m) {
        do {
            i = i + 1;
            *LOM_I2P(int *, cnt + -4 + i * 4) = 0;
            *LOM_I2P(int *, first + -4 + i * 4) = 0;
        } while (i < m);
    }
    eng_qsort(LOM_I2P(void *, recs), n, LOM_SZ(0x2c, 48), g11_509260);
    i = 0;
    if (0 < n) {
        int off = 0;
        do {
            int k = *LOM_I2P(int *, recs + LOM_SZ(8, 12) + off) * 4;
            if (*LOM_I2P(int *, cnt + k) == 0)
                *LOM_I2P(int *, first + k) = i;
            int *p = LOM_I2P(int *, recs + LOM_SZ(8, 12) + off);
            off = off + LOM_SZ(0x2c, 48);
            p = LOM_I2P(int *, cnt + *p * 4);
            i = i + 1;
            *p = *p + 1;
        } while (i < n);
    }
    f509680();
    f0 = 1;
}
