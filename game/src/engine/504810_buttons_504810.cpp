#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/res_mgr.h"
extern int g_58364c;
extern int g_586798;
struct E4Bt {
    lom_iptr p; int a, b, c, d;
    E4Bt(lom_iptr p_, int a_, int b_, int c_, int d_)
    {
        g_58364c += 0x14;
        p = p_;
        a = a_;
        b = b_;
        c = c_;
        d = d_;
    }
    ~E4Bt() { g_58364c -= 0x14; }
};
struct E4Bw {
    void f496340(E4Bt *r, int x, int y, int z) __asm__("__ZN5D4Pl218surface_blit_keyedEP4D4Spiih");
};
struct E4Bg : ResMgr {
    E4Bw *display_lock_back_buffer() __asm__("__ZN6G4CGfx24display_lock_back_bufferEv");
};
extern E4Bg g_584ae8;
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/game/records/EntityClass.h"
#include "../../include/lom/types/entity.h"
#include "../../include/lom/types/aux_base.h"
#include "../../include/lom/types/entity_table.h"
#include "../../include/lom/types/cell.h"
#include "../../include/lom/types/loc.h"
#include "../../include/lom/game/records/TileDefs.h"
#include "../../include/lom/types/map.h"
#include "../../include/lom/game/records/LocObs_2.h"
#include "../../include/lom/game/records/MapGuard.h"
#include "../../include/lom/game/records/Rec1k.h"
#include "../../include/lom/types/player.h"
#include "../../include/lom/types/game_state.h"
struct E4Bs : GameState {
    void buttons_504810();
};
void E4Bs::buttons_504810()
{
    if (g_586798 == 0) {
        lom_iptr base = (lom_iptr)((char *)this + (2352));
        E4Bt a1(base, 0xa1, 0x1c, 0x48, 0x81);
        E4Bt a2(base, 0x177, 0x15, 0x6f, 0x7a);
        E4Bt a3(base, 0x210, 0x4a, 0x28, 0x4f);
        E4Bt a4(base, 0x1e5, 0x99, 0x5c, 0xa8);
        E4Bt b1(base, 0x153, 0xdd, 0x93, 0x80);
        E4Bt b2(base, 0xa4, 0xd6, 0x87, 0x8f);
        E4Bt b3(base, 0x43, 0xc3, 0x40, 0x6f);
        E4Bt b4(base, 0x34, 0x50, 0x4b, 0x73);
        E4Bt b5(base, 0x11b, 0x187, 0x3e, 0x47);
        E4Bw *w = g_584ae8.display_lock_back_buffer();
        w->f496340(&a1, 0xa1, 0x1c, 0);
        w->f496340(&a2, 0x177, 0x15, 0);
        w->f496340(&a3, 0x210, 0x4a, 0);
        w->f496340(&a4, 0x1e5, 0x99, 0);
        w->f496340(&b1, 0x153, 0xdd, 0);
        w->f496340(&b2, 0xa4, 0xd6, 0);
        w->f496340(&b3, 0x43, 0xc3, 0);
        w->f496340(&b4, 0x34, 0x50, 0);
        if (fb8[2].f00 != 0 && fb8[2].f58 != 0)
            w->f496340(&b5, 0x204, 0x98, 0);
        g_584ae8.display_unlock_back_buffer(w);
        g_584ae8.win_redraw_all(1);
        g_584ae8.display_present_back_buffer();
    }
}
