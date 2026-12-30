#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g6sw.h"
struct Q {
    void imp_player_set_heading(int) __asm__("__ZN6G7Tr3b24mount_sprites_set_facingEi");
};
extern int g_5aeef4;
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/army_unit.h"
struct Self : ArmyUnit {
    int army_tu_419af0(int a, int b);
    int c() __asm__("__ZN6ArmyQL18army_player_420580Ev");
    Map *g() __asm__("__ZN4G9Ct7map_getEv");
    void d(int) __asm__("__ZN6Holder1fEi$147de341");
    void e() __asm__("__ZN5Ar42115army_begin_stepEv");
};
int Self::army_tu_419af0(int a, int b)
{
    if (c())
        return 0;
    this->f53c = this->f540;
    g_5aeef4 = 1;
    if (location != b) {
        int d_ = g()->direction(location, b);
        g_5aeef4 = 1;
        if (d_ < 8) {
            d(d_);
            lom_cst(8, &(PF(this, int, 136)),  (d_));
            ((Q *)&PF(this, char, 2224))->imp_player_set_heading(d_);
            if (PF(this, G6Sw *, 2320))
                PF(this, G6Sw *, 2320)->imp_player_set_heading(d_);
            G6Sw *r = PF(this, G6Sw *, 2336);
            int v = PF(this, int, 136);
            if (r)
                r->imp_player_set_heading(v);
            e();
        }
    }
    return 1;
}
