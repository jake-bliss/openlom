#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
extern int path_indicator_imp;
extern int *g_5ae970;
extern int g_5a9de8;
extern Map g_5ae958;
struct E3Pool {
    int path_pool_next_step(int *p, int z) __asm__("__ZN7G1CRuns19path_pool_next_stepEPii");
};
extern E3Pool path_step_pool;
struct E3Obj {
    int f531fb0(int a, void *u) __asm__("__ZN4D2Bo9best_slotEjPc");
};
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/army_unit.h"
struct __attribute__((aligned(8))) E3Army : ArmyUnit {
    int f4192c0() __asm__("__ZN5ArmyH22army_min_movement_leftEv");
    int f420580() __asm__("__ZN6ArmyQL18army_player_420580Ev");
    int f507200() __asm__("__ZN5G11Ja23army_slot_min_e8_507200Ev");
    int army_turns_to_destination() __asm__("__ZN8G1CArmyC25army_turns_to_destinationEv");
    int f4c2a10(int x) __asm__("__ZN5G8Ent7f4c2a10Ei");
    E3Obj *map_get() __asm__("__ZN4G9Ct7map_getEv");
};
struct E3Lst : EntityTable {
    void f4fbe20() __asm__("__ZN5G10Lr21path_marker_clear_allEv");
    void path_marker_show_route(E3Army *a);
};
struct E3Rec : Cls8 {};
#define recs ((E3Rec *)aux)
#define R(k) ((E3Rec *)((k) + LOM_P2I(recs)))
#define R2(k) ((E3Rec *)(LOM_P2I(recs) + (k)))
void E3Lst::path_marker_show_route(E3Army *a)
{
    int cap = a->f4192c0();
    if (recs != 0 && a->f420580() == 0) {
        f4fbe20();
        int pos = a->f538;
        if (pos >= 0) {
            int cur = a->location;
            int i = -1;
            int off;
            int flag = 0;
            int total = 0;
            if (i < first_dynamic) {
                off = -0x58;
                while (i < first_dynamic) {
                    int idx = path_step_pool.path_pool_next_step(&pos, 0);
                    if (idx == 8)
                        break;
                    i++;
                    off += 0x58;
                    cur = g_5ae970[idx + cur * 8];
                    g_5ae958.tile_flags(cur);
                    int x = a->f4c2a10(a->map_get()->f531fb0(cur, a));
                    total += x;
                    R(( lom_ix ( ( off ) ) - - 88 ) / 88 * 160 + - 160)->f50 = x;
                    R(( lom_ix ( ( off ) ) - - 88 ) / 88 * 160 + - 160)->f54 = idx;
                    lom_cst(8, &(((E3Rec *)(((lom_ix((off)) - -88) / 88 * 160 + -160) + lom_p2i(recs)))->loc1c),  (cur));
                    R(( lom_ix ( ( off ) ) - - 88 ) / 88 * 160 + - 160)->set_flag2(1);
                    R(( lom_ix ( ( off ) ) - - 88 ) / 88 * 160 + - 160)->f4f5a90(path_indicator_imp);
                    flag = cap < x;
                    R(( lom_ix ( ( off ) ) - - 88 ) / 88 * 160 + - 160)->f4f5b30(flag);
                    R(( lom_ix ( ( off ) ) - - 88 ) / 88 * 160 + - 160)->f44 = flag;
                    R(( lom_ix ( ( off ) ) - - 88 ) / 88 * 160 + - 160)->vslot7();
                    cap -= x;
                }
            }
            if (i >= 0) {
                if (flag == 0) {
                    int o2 = i * 0x58;
                    R(( lom_ix ( ( o2 ) ) - 0 ) / 88 * 160 + 0)->f4f5b30(2);
                    R(( lom_ix ( ( o2 ) ) - 0 ) / 88 * 160 + 0)->f44 = 2;
                } else {
                    int o3 = i * 0x58;
                    R(( lom_ix ( ( o3 ) ) - 0 ) / 88 * 160 + 0)->f4f5b30(3);
                    R(( lom_ix ( ( o3 ) ) - 0 ) / 88 * 160 + 0)->f44 = 3;
                }
            }
            if (a->f507200() > 0)
                g_5a9de8 = a->army_turns_to_destination();
            build_sorted_b();
        }
    }
}
