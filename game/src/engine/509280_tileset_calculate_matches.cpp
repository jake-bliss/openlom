#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
extern "C" void *memset(void *, int, unsigned) __asm__("_lom_crt_memset");
#pragma intrinsic(memset)
#include "../../include/lom/types/res_mgr.h"
extern ResMgr g_584ae8;
struct G11Tm {
    int f0, f4, f8;
    lom_iptr recs;
    lom_iptr f10;
    int f14;
    int *typ;
    lom_iptr first;
    lom_iptr cnt;
    lom_iptr f24;
    int f28, n2c;
    int out_n;
    lom_iptr out;
    int *used;
    int *tileset_calculate_matches(int row, int *ids);
    void f5091c0() __asm__("__ZN5G11Ix25tileset_build_match_indexEv");
};
int *G11Tm::tileset_calculate_matches(int row, int *ids)
{
    unsigned bits[8];
    memset(used, 0, n2c * 4);
    if (row >= 0 && row < f14) {
        int k = 0;
        unsigned *bp = bits;
        for (;;) {
            int id = *LOM_I2P(int *, LOM_P2I(ids) - LOM_P2I(bits) + LOM_P2I(bp));
            if (!(id >= 0 && id < n2c)) {
                g_584ae8.nop_5047d0("TileSet::CalculateMatches - invalid texture\r\n");
                return 0;
            }
            int t = typ[id];
            if (t < 0) {
                g_584ae8.nop_5047d0("TileSet::CalculateMatches - texture has invalid type\r\n");
                return 0;
            }
            k++;
            *bp = 1 << (t & 0x1f);
            bp++;
            if (k > 7) {
                if (f0 == 0)
                    f5091c0();
                int *res = &out_n;
                int a = row * 4;
                *res = 0;
                int s = *LOM_I2P(int *, a + first);
                if (s < *LOM_I2P(int *, a + cnt) + s) {
                    int off = s * LOM_SZ(0x2c, 48);
                    do {
                        lom_iptr base = recs;
                        int j = 0;
                        unsigned *b = bits;
                        unsigned *m = LOM_I2P(unsigned *, off + LOM_SZ(0xc, 0x10) + base);
                        do {
                            if ((*b & *m) == 0)
                                break;
                            j++;
                            (LOM_UNSHIFTED("src/eng/509280_tileset_calculate_matches.cpp:63: ++: ++ by 4 bytes is 8 native bytes"), m++);
                            b++;
                        } while (j < 8);
                        if (j == 8 && (j = 0, 0 < *LOM_I2P(int *, off + LOM_SZ(4, 8) + base))) {
                            do {
                                int *cn = LOM_I2P(int *, f24);
                                int e = *(int *)( lom_cld ( 8 , & (*LOM_I2P(int *, off + base) ) ) + j * 4);
                                if (*LOM_I2P(int *, LOM_P2I(used) + e * 4) == 0) {
                                    int e2 = *(int *)( lom_cld ( 8 , & (*LOM_I2P(int *, off + base) ) ) + j * 4);
                                    used[e2] = used[e2] + 1;
                                    *LOM_I2P(int *, out + *res * 4) = *(int *)(lom_cld ( 8 , & ( *LOM_I2P(int *, off + recs) ) ) + j * 4);
                                    *res = *res + 1;
                                }
                                base = recs;
                                j++;
                            } while (j < *LOM_I2P(int *, off + LOM_SZ(4, 8) + base));
                        }
                        s++;
                        off += LOM_SZ(0x2c, 48);
                    } while (s < *LOM_I2P(int *, a + cnt) + *LOM_I2P(int *, a + first));
                }
                return res;
            }
        }
    }
    g_584ae8.nop_5047d0("TileSet::CalculateMatches - invalid self\r\n");
    return 0;
}
