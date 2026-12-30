#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/views.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
#pragma intrinsic(memset)
int *E4Ts2::tileset_self_match(int sel)
{
    char msg[52];
    int *po;
    int cur, off, j, k;
    lom_iptr base;
    unsigned *pu;
    int bitm = 1 << sel;
    memset(marks, 0, len * 4);
    if (sel < 0 || m <= sel) {
        f53a090(msg, g_573820, sel);
        OutputDebugStringA(msg);
        sel = 0;
    }
    if (f0 == 0)
        f5091c0();
    po = &outn;
    sel = sel * 4;
    *po = 0;
    cur = *LOM_I2P(int *, sel + first);
    if (cur < *LOM_I2P(int *, sel + cnt) + cur) {
        off = cur * LOM_SZ(0x2c, 48);
        do {
            base = recs;
            j = 0;
            pu = LOM_I2P(unsigned *, off + LOM_SZ(0xc, 0x10) + base);
            do {
                if ((*pu & bitm) == 0)
                    break;
                j++;
                (LOM_UNSHIFTED("src/eng/509420_tileset_self_match.cpp:35: ++: ++ by 4 bytes is 8 native bytes"), pu++);
            } while (j < 8);
            if (j == 8 && (j = 0, 0 < *LOM_I2P(int *, off + LOM_SZ(4, 8) + base))) {
                do {
                    int *mk = marks;
                    if (*(int *)((char *)mk + *(int *)(lom_cld ( 8 , & ( *LOM_I2P(int *, off + base) ) ) + j * 4) * 4) == 0) {
                        k = *(int *)( lom_cld ( 8 , & (*LOM_I2P(int *, off + base) ) ) + j * 4);
                        mk[k] = mk[k] + 1;
                        *LOM_I2P(int *, out + *po * 4) = *(int *)(lom_cld ( 8 , & ( *LOM_I2P(int *, off + recs) ) ) + j * 4);
                        *po = *po + 1;
                    }
                    base = recs;
                    j++;
                } while (j < *LOM_I2P(int *, off + LOM_SZ(4, 8) + base));
            }
            cur++;
            off += LOM_SZ(0x2c, 48);
        } while (cur < *LOM_I2P(int *, sel + cnt) + *LOM_I2P(int *, sel + first));
    }
    return po;
}
