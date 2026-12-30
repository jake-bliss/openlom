#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct T44f280 : GameState {
    void net_handle_set_city_building(int *p);
};
void T44f280::net_handle_set_city_building(int *p)
{
    world_give_building(p[0], (LOM_UNSHIFTED("src/eng/44f280_net_handle_set_city_building.cpp:7: []: object of unknown layout"), p[1]), (LOM_UNSHIFTED("src/eng/44f280_net_handle_set_city_building.cpp:7: []: object of unknown layout"), p[2]), (LOM_UNSHIFTED("src/eng/44f280_net_handle_set_city_building.cpp:7: []: object of unknown layout"), p[3]), (LOM_UNSHIFTED("src/eng/44f280_net_handle_set_city_building.cpp:7: []: object of unknown layout"), p[4]));
}
