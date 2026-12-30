#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/views.h"
struct E4Th3 {
    void map_pathfinder_dtor();
    void map_pathfinder_free() __asm__("__ZN5G12Z919map_pathfinder_freeEv");
};
void E4Th3::map_pathfinder_dtor()
{
    map_pathfinder_free();
}
