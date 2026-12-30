#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/c_g11id.h"
extern char path_step_pool[];
struct MpV {
    Map *map_get() __asm__("__ZN4G9Ct7map_getEv");
};
struct Ca {
    int path_pool_next_step(int *, int) __asm__("__ZN7G1CRuns19path_pool_next_stepEPii");
};
extern float g_54d438, g_54d43c;
extern int *g_5ae970;
struct ArmyZ : ArmyA {
    void army_tu_41ae90();
    Map *map() { return ((MpV *)this)->map_get(); }
    int f420580() __asm__("__ZN6ArmyQL18army_player_420580Ev");
};
void ArmyZ::army_tu_41ae90()
{
    int i;
    for (i = 0; i < unit_count; i++)
        if (((G11Id *)&slots[i])->f521e30())
            break;
    if (i == unit_count)
        return;
    int l1 = this->location;
    int x = l1 % map()->lw;
    int l2 = this->location;
    int y = l2 / map()->lw;
    struct __attribute__((aligned(8))) Fr {
        float hi; float  h;
        int k; char lom_gap_0[4]; int  n;
        float lo;
        float out[11];
    } f;
    if (!f420580())
        map()->fn_4a6600_2(f.out, x, y);
    else
        map()->fn_4a6700(f.out, x, y, this);
    f.h = ((ArmyUnit *)this)->army_tu_41ae30();
    float &f59c = PF(this, float, 2344);
    float &f5a0 = PF(this, float, 2348);
    float &f5a4 = PF(this, float, 2352);
    float &f5a8 = PF(this, float, 2356);
    if (PF(this, int, 2184) < 0) {
        float A = f.h + f.out[2];
        float x1 = A - g_54d438;
        f59c = A;
        float B = (x1 < f5a8) ? f5a8 : x1;
        f5a0 = B;
        f5a4 = (A - f5a8) * g_54d43c;
        return;
    }
    f.k = ( lom_cld ( 8 , & PF(this, int, 2184 ) ));
    int dir = ((Ca *)&path_step_pool)->path_pool_next_step(&f.k, 0);
    float S = f.h + f.out[2];
    f.n = 1;
    int e = g_5ae970[dir + this->location * 8];
    f5a4 = -0.5f;
    f.hi = S;
    f.lo = S;
    if (dir != 8) {
        for (;;) {
            int bx = e % map()->lw;
            int by = e / map()->lw;
            if (!f420580())
                map()->fn_4a6600_2(f.out, bx, by);
            else
                map()->fn_4a6700(f.out, bx, by, this);
            float T = f.h + f.out[2];
            float Q = (T - f5a8) / (float)f.n;
            float P = f5a4;
            float R = (P < Q) ? Q : P;
            f5a4 = R;
            if (f.hi < T)
                f.hi = T;
            if (!(f.lo < T))
                f.lo = T;
            if (f.k < 0)
                break;
            dir = ((Ca *)&path_step_pool)->path_pool_next_step(&f.k, 0);
            e = g_5ae970[dir + e * 8];
            f.n++;
            if (dir == 8)
                break;
        }
    }
    float y2 = f.hi - g_54d438;
    float u = f5a8;
    if (u < y2)
        u = y2;
    f5a0 = u;
    f59c = f.lo;
}
