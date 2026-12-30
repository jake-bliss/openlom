#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/sound_manager.h"
extern int local_player_record_index;
extern Rec1k g_rec_5a7d90[];
extern float g_586754, g_586750;
int SoundManager::f41ee00(int id)
{
    ArmyUnit *n = g_state.find_unit(id, 0);
    if (n == 0) return 0;
    Rec1k *rr = &g_rec_5a7d90[local_player_record_index];
    if (n->owner == rr->state && flag != 0) return -4;
    void *c = n->f431160(0);
    int o = n->owner;
    int g = local_player_record_index;
    if (c != 0) {
        if (o == g) return -4;
        fb = fb - (float)n->f421960();
    } else if (o == g) {
        fa = fa - (float)n->f421960();
    } else {
        fb = fb - (float)n->f421960();
    }
    double r = (double)fa / g_586754;
    float t = (float)r;
    int a;
    if (r >= 0.95) a = 0;
    else if (t >= 0.76) a = -1;
    else if (t >= 0.51) a = -2;
    else if (t >= 0.26) a = -3;
    else a = -4;
    r = (double)fb / g_586750;
    t = (float)r;
    int b;
    if (r >= 0.95) b = 0;
    else if (t >= 0.76) b = 1;
    else if (t >= 0.51) b = 2;
    else if (t >= 0.26) b = 3;
    else b = 4;
    return b + a;
}
