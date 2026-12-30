#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/lp64.h"
extern char player_table[];
int G4CCom::f47c610(int *p)
{
    G4CEn *e = f485080(p[0], 0x2f);
    if (e == 0)
        return 0;
    e->f4176d0(0);
    lom_iptr i = lom_cld(8, &(e->f48));
    G4CPl *r;
    if (i < 0 || i >= 16)
        r = 0;
    else
        r = LOM_I2P(G4CPl *, ( ( lom_ix ( i * 0x1d84 ) - 0 ) / 7556 * 8384 + 0 ) + LOM_P2I(&player_table));
    if (r != 0) {
        if (r->f4bb5a0() != 0) {
            G4CPk b;
            b.d[0] = p[0];
            b.d[1] = (LOM_UNSHIFTED("src/eng/47c610_com_47c610.cpp:20: []: object of unknown layout"), p[1]);
            b.d[2] = (LOM_UNSHIFTED("src/eng/47c610_com_47c610.cpp:21: []: object of unknown layout"), p[2]);
            b.d[3] = (LOM_UNSHIFTED("src/eng/47c610_com_47c610.cpp:22: []: object of unknown layout"), p[3]);
            b.d[5] = (LOM_UNSHIFTED("src/eng/47c610_com_47c610.cpp:23: []: object of unknown layout"), p[5]);
            b.d[4] = lom_cld(8, &(e->f1c));
            b.d[6] = (LOM_UNSHIFTED("src/eng/47c610_com_47c610.cpp:25: []: object of unknown layout"), p[6]);
            b.d[7] = (LOM_UNSHIFTED("src/eng/47c610_com_47c610.cpp:26: []: object of unknown layout"), p[7]);
            b.d[8] = (LOM_UNSHIFTED("src/eng/47c610_com_47c610.cpp:27: []: object of unknown layout"), p[8]);
            path_request_submit(b.d, (LOM_UNSHIFTED("src/eng/47c610_com_47c610.cpp:28: []: object of unknown layout"), p[9]));
        }
    }
    return 1;
}
