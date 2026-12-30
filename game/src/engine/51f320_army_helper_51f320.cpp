#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int ai_event_type, event_army, event_army2, event_city, event_building, g_5d2ee4; extern long game_script_vm;
struct CS {
    int *a(int) __asm__("__ZN3Map14loc_first_armyEi");
    int b(int, int) __asm__("__ZN3Map20loc_find_id_of_classEii");
};
struct O {
    void m(long, int) __asm__("__ZN6List3c25event_alarm_list_fire_keyEli");
};
extern CS g_5ae958;
extern O g_5aeea0;
extern int map_loc_count;
void __stdcall army_helper_51f320(char *p)
{LOM_UNSHIFTED("src/eng/417930_army_tu_417930.cpp: view parted type: A:__Z18army_helper_51f320Pc:0 + 0x0 as T:E7@src/eng/417930_army_tu_417930.cpp");
    event_army = ( lom_cld ( 8 , & PF(p, int, 80 ) ));
    int e = PF(p, int, 2204);
    if (e < 0 || e >= map_loc_count) {
        event_army2 = -1;
        event_city = -1;
        event_building = -1;
        g_5d2ee4 = -1;
    } else {
        int *q = g_5ae958.a(e);
        if (q == 0)
            event_army2 = -1;
        else
            event_army2 = lom_cld(8, &(q[(20)]));
        event_city = g_5ae958.b(PF(p, int, 2204), 3);
        event_building = g_5ae958.b(PF(p, int, 2204), 2);
        g_5d2ee4 = g_5ae958.b(PF(p, int, 2204), 1);
    }
    ai_event_type = 0x12;
    g_5aeea0.m(game_script_vm, PF(p, int, 2212));
    PF(p, int, 2212) = -1;
}
