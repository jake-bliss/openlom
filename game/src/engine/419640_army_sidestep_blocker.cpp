#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g7tr3b.h"
#include "../../include/lom/types/c_g6sw.h"
extern Map g_5ae958;
extern char path_step_pool[];
struct MpS {
    Map *map_get() __asm__("__ZN4G9Ct7map_getEv");
};
struct Ca {
    void path_pool_next_step(int *, int) __asm__("__ZN7G1CRuns19path_pool_next_stepEPii");
    void f427900(int, int) __asm__("__ZN4Bits18path_pool_set_stepEih");
    void path_pool_release_path(int *) __asm__("__ZN7G1CRuns22path_pool_release_pathEPi");
};
extern int g_5aeef4;
struct ArmyY : ArmyA {
    int army_sidestep_blocker(int d, int a1, int a2);
    Map *map() { return ((MpS *)this)->map_get(); }
    int f420910(int, int) __asm__("__ZN4Self17army_can_step_dirEii");
    void f4f5b70(int) __asm__("__ZN6Holder1fEi$147de341");
    int f420560() __asm__("__ZN4Self14army_tu_420560Ev");
    void f419520(int) __asm__("__ZN4Self14army_tu_419520Ei");
    int f419590(int, int, int, int *, int *) __asm__("__ZN4Self14army_tu_419590EiiiPiS0_");
    void f421180() __asm__("__ZN5Ar42115army_begin_stepEv");
};
#define SEQ(nb, dir)                                         \
    do {                                                     \
        v = map()->direction(nb, a2);                          \
        Ca *c = (Ca *)&path_step_pool;                              \
        c->path_pool_next_step(&PF(this, int, 0x538), 1);                \
        c->f427900(PF(this, int, 0x538), v);                 \
        f4f5b70(dir);                                        \
        PF(this, int, 0x44) = dir;                           \
        ((G7Tr3b *)((char *)this + 0x55c))->mount_sprites_set_facing(dir);       \
        if (PF(this, G6Sw *, 0x58c))                           \
            PF(this, G6Sw *, 0x58c)->imp_player_set_heading(dir);             \
        if (PF(this, G6Sw *, 0x598))                           \
            PF(this, G6Sw *, 0x598)->imp_player_set_heading(dir);             \
    } while (0)
int ArmyY::army_sidestep_blocker(int d, int a1, int a2)
{
    int v;
    int b2;
    int lo = (d - 1) & 7;
    int hi = (d + 1) & 7;
    int loc = this->location;
    int nb1 = map()->neighbours[lo + loc * 8];
    int nb2 = map()->neighbours[hi + this->location * 8];
    int r1 = g_5ae958.loc_find_id_of_class(nb1, 0);
    int r2 = g_5ae958.loc_find_id_of_class(nb2, 0);
    int q1 = f420910(this->location, lo);
    int q2 = f420910(this->location, hi);
    if (!(d & 1)) {
        if (q1 && r1 == -1 && map()->map_adjacent(nb1, a2)) {
            do { v = map()->direction(nb1, a2); Ca *c = (Ca *)&path_step_pool; c->path_pool_next_step(&PF(this, int, 2184), 1); c->f427900(PF(this, int, 2184), v); f4f5b70(lo); lom_cst(8, &(PF(this, int, 136)),  (lo)); ((G7Tr3b *)((char *)this + (2224)))->mount_sprites_set_facing(lo); if (PF(this, G6Sw *, 2320)) PF(this, G6Sw *, 2320)->imp_player_set_heading(lo); if (PF(this, G6Sw *, 2336)) PF(this, G6Sw *, 2336)->imp_player_set_heading(lo); } while (0);
            goto end;
        }
        if (q2 && r2 == -1 && map()->map_adjacent(nb2, a2)) {
            do { v = map()->direction(nb2, a2); Ca *c = (Ca *)&path_step_pool; c->path_pool_next_step(&PF(this, int, 2184), 1); c->f427900(PF(this, int, 2184), v); f4f5b70(hi); lom_cst(8, &(PF(this, int, 136)),  (hi)); ((G7Tr3b *)((char *)this + (2224)))->mount_sprites_set_facing(hi); if (PF(this, G6Sw *, 2320)) PF(this, G6Sw *, 2320)->imp_player_set_heading(hi); if (PF(this, G6Sw *, 2336)) PF(this, G6Sw *, 2336)->imp_player_set_heading(hi); } while (0);
            goto end;
        }
        if (f420560()) {
            f419520(a1);
            if (PF(this, int, 2184) >= 0)
                ((Ca *)&path_step_pool)->path_pool_release_path(&PF(this, int, 2184));
            this->flags |= 0x80;
        }
        return 0;
    }
    if (q1 && r1 == -1 && map()->map_adjacent(nb1, a2)) {
        do { v = map()->direction(nb1, a2); Ca *c = (Ca *)&path_step_pool; c->path_pool_next_step(&PF(this, int, 2184), 1); c->f427900(PF(this, int, 2184), v); f4f5b70(lo); lom_cst(8, &(PF(this, int, 136)),  (lo)); ((G7Tr3b *)((char *)this + (2224)))->mount_sprites_set_facing(lo); if (PF(this, G6Sw *, 2320)) PF(this, G6Sw *, 2320)->imp_player_set_heading(lo); if (PF(this, G6Sw *, 2336)) PF(this, G6Sw *, 2336)->imp_player_set_heading(lo); } while (0);
        goto end;
    }
    if (q2 && r2 == -1 && map()->map_adjacent(nb2, a2)) {
        do { v = map()->direction(nb2, a2); Ca *c = (Ca *)&path_step_pool; c->path_pool_next_step(&PF(this, int, 2184), 1); c->f427900(PF(this, int, 2184), v); f4f5b70(hi); lom_cst(8, &(PF(this, int, 136)),  (hi)); ((G7Tr3b *)((char *)this + (2224)))->mount_sprites_set_facing(hi); if (PF(this, G6Sw *, 2320)) PF(this, G6Sw *, 2320)->imp_player_set_heading(hi); if (PF(this, G6Sw *, 2336)) PF(this, G6Sw *, 2336)->imp_player_set_heading(hi); } while (0);
        goto end;
    }
    b2 = a2;
    if (f419590(this->location, a1, a2, &a2, &d)) {
        v = map()->direction(this->location, a2);
        f4f5b70(v);
        lom_cst(8, &(PF(this, int, 136)),  (v));
        ((G7Tr3b *)((char *)this + (2224)))->mount_sprites_set_facing(v);
        if (PF(this, G6Sw *, 2320))
            PF(this, G6Sw *, 2320)->imp_player_set_heading(v);
        if (PF(this, G6Sw *, 2336))
            PF(this, G6Sw *, 2336)->imp_player_set_heading(PF(this, int, 136));
        ((Ca *)&path_step_pool)->f427900(PF(this, int, 2184), map()->direction(a2, d));
        ((Ca *)&path_step_pool)->f427900(PF(this, int, 2184) + 1, map()->direction(d, b2));
    end:
        f421180();
        g_5aeef4 = 1;
        return 1;
    }
    if (f420560()) {
        f419520(a1);
        if (PF(this, int, 2184) >= 0)
            ((Ca *)&path_step_pool)->path_pool_release_path(&PF(this, int, 2184));
    }
    return 0;
}
