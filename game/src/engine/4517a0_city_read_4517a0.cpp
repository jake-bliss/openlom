#define LOM_BIND_0 __asm__("__ZN7T452c2016city_scalar_dtorEj")
#define LOM_BIND_1 __asm__("__ZN4City6vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN7Holder66vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN4City6vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN4City6vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN4City6vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN4City6vslot7Ev")
#define LOM_BIND_8 __asm__("__ZN4City6vslot8EPv")
#define LOM_BIND_10 __asm__("__ZN7Holder67vslot10El")
#define LOM_BIND_11 __asm__("__ZN4City7vslot11Ev")
#define LOM_BIND_12 __asm__("__ZN4City7vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN4City7vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN4City7vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN4City7vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN7Holder67vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN7Holder67vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN4City7vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
struct T4517a0 : Entity {
    int pre(void *fp) __asm__("__ZN4City4readEPv");
    Map *get_map() __asm__("__ZN4G9Ct7map_getEv");
};
struct City : T4517a0 {
    virtual int vslot9(void *fp);
};
int City::vslot9(void *fp)
{LOM_UNSHIFTED("src/eng/44ecf0_city_tu_44ecf0.cpp: view parted flow: A:__ZN4City6vslot9EPv:t + 0x0 as T:A6@src/eng/41a7d0_army_vslot6_41a7d0.cpp"); LOM_UNSHIFTED("src/eng/450800_city_set_data_field.cpp: view parted flow: A:__ZN4City6vslot9EPv:t + 0x0 as V:__ZN3Map17loc_find_of_classEii:e:51288@src/eng/4a8330_loc_find_of_class.cpp"); LOM_UNSHIFTED("src/eng/4512b0_net_handle_set_city_data.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as A:__ZN4City6vslot9EPv:t"); LOM_UNSHIFTED("src/eng/4517a0_city_read_4517a0.cpp: view parted base: T:T4517a0@src/eng/4517a0_city_read_4517a0.cpp + 0x0 as T:Entity@src/eng/4517a0_city_read_4517a0.cpp");
    if (!pre(fp))
        return 0;
    get_map()->insert_entity(this, location);
    return 1;
}

__asm__(".weak_definition __ZTV4City");
