#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct TA : Entity {
    int g(int a, int b) __asm__("__ZN4City11city_ret1_8Eii");
};
struct T44f440 : GameState {
    int net_handle_set_city_building_data(int *p);
};
int T44f440::net_handle_set_city_building_data(int *p)
{
    Entity *x = find(p[0], 3);
    Entity *y = find(p[0], 2);
    if (x != 0)
        return ((TA *)x)->g((LOM_UNSHIFTED("src/eng/44f440_net_handle_set_city_building_data.cpp:16: []: object of unknown layout"), p[1]), (LOM_UNSHIFTED("src/eng/44f440_net_handle_set_city_building_data.cpp:16: []: object of unknown layout"), p[2]));
    if (y != 0)
        return y->bldg_set_43f4e0((LOM_UNSHIFTED("src/eng/44f440_net_handle_set_city_building_data.cpp:18: []: object of unknown layout"), p[1]), (LOM_UNSHIFTED("src/eng/44f440_net_handle_set_city_building_data.cpp:18: []: object of unknown layout"), p[2]));
    return 0;
}
