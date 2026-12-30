#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders_script.h"
extern GameStateB9 g_5aa12c;
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
extern "C" int f53ac20(void *);
#endif
int TableB9::load_a(void *fp, int append, int tail)
{LOM_UNSHIFTED("src/eng/4f7120_sprites_load.cpp: view parted flow: V:__ZN7TableB96load_aEPvii:e~10:51594@src/eng/4f7120_sprites_load.cpp + 0x0 as V:__ZN7TableB96load_aEPvii:e~20:51594@src/eng/4f7120_sprites_load.cpp"); LOM_UNSHIFTED("src/eng/4f7120_sprites_load.cpp: view parted flow: V:__ZN7TableB96load_aEPvii:e~11:51594@src/eng/4f7120_sprites_load.cpp + 0x0 as V:__ZN7TableB96load_aEPvii:e~20:51594@src/eng/4f7120_sprites_load.cpp"); LOM_UNSHIFTED("src/eng/4f7120_sprites_load.cpp: view parted flow: V:__ZN7TableB96load_aEPvii:e~12:51594@src/eng/4f7120_sprites_load.cpp + 0x0 as V:__ZN7TableB96load_aEPvii:e~20:51594@src/eng/4f7120_sprites_load.cpp"); LOM_UNSHIFTED("src/eng/4f7120_sprites_load.cpp: view parted flow: V:__ZN7TableB96load_aEPvii:e~13:51594@src/eng/4f7120_sprites_load.cpp + 0x0 as V:__ZN7TableB96load_aEPvii:e~20:51594@src/eng/4f7120_sprites_load.cpp"); LOM_UNSHIFTED("src/eng/4f7120_sprites_load.cpp: view parted flow: V:__ZN7TableB96load_aEPvii:e~14:51594@src/eng/4f7120_sprites_load.cpp + 0x0 as V:__ZN7TableB96load_aEPvii:e~20:51594@src/eng/4f7120_sprites_load.cpp"); LOM_UNSHIFTED("src/eng/4f7120_sprites_load.cpp: view parted flow: V:__ZN7TableB96load_aEPvii:e~15:51594@src/eng/4f7120_sprites_load.cpp + 0x0 as V:__ZN7TableB96load_aEPvii:e~20:51594@src/eng/4f7120_sprites_load.cpp"); LOM_UNSHIFTED("src/eng/4f7120_sprites_load.cpp: view parted flow: V:__ZN7TableB96load_aEPvii:e~9:51594@src/eng/4f7120_sprites_load.cpp + 0x0 as V:__ZN7TableB96load_aEPvii:e~20:51594@src/eng/4f7120_sprites_load.cpp");
    if (fp == 0)
        return 0;
    if (append == 0)
        f4f5d20();
    lom_cst(8, &(no_sort),  (1));
    int n;
    eng_fread(&n, 4, 1, fp);
    for (int i = 0; i < n; i++) {
        int cls;
        Entity *e;
        eng_fread(&cls, 4, 1, fp);
#ifdef __LP64__
        lom_dbg_tn("spr", i, cls, f53ac20(fp), n);
#endif
        switch (cls) {
        case 0: e = (Entity *)new ArmyC; break;
        case 1: e = (Entity *)new Sp60; break;
        case 2: e = (Entity *)new BldgC; break;
        case 3: e = (Entity *)new City; break;
        case 4: e = (Entity *)new Cls4; break;
        case 7: e = f47cbd0(); break;
        case 8: e = (Entity *)new Cls8; break;
        case 9: e = (Entity *)new Cls9; break;
        default:
            g_584ae8.f5047d0("Unrecognized sprite type");
            return 0;
        }
        e->table = this;
        e->read(fp);
        if ((i & 7) == 7)
            g_5aa12c.f487730(fp);
    }
    if (append)
        f4f76b0();
    if (tail) {
        eng_fread(combat_attacker_unit_outcomes, 0xb4, 1, fp);
        eng_fread(combat_defender_unit_outcomes, 0xb4, 1, fp);
    }
    lom_cst(8, &(no_sort),  (0));
    build_sorted_b();
    return 1;
}
