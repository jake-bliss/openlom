#define LOM_BIND_0 __asm__("__ZN7T452c2016city_scalar_dtorEj")
#define LOM_BIND_1 __asm__("__ZN4City6vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN7Holder66vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN4City6vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN4City6vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN4City6vslot6Ei")
#define LOM_BIND_8 __asm__("__ZN4City6vslot8EPv")
#define LOM_BIND_9 __asm__("__ZN4City6vslot9EPv")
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
extern "C" int __cdecl f5394a0(float);
struct XfQ {
    void f469ae0(float *v) __asm__("__ZN8G3DLight16light_offset_posEPf");
};
extern XfQ g_5876d0;
struct CityZ : Entity {
    Map *map_get() __asm__("__ZN4G9Ct7map_getEv");
};
struct City : CityZ {
    virtual void vslot7();
};
void City::vslot7()
{LOM_UNSHIFTED("src/eng/451500_city_on_place_451500.cpp: view parted base: T:CityZ@src/eng/451500_city_on_place_451500.cpp + 0x0 as T:Entity@src/eng/451500_city_on_place_451500.cpp");
    if (lom_cld(8, &(EF(int, 88))) != 0) {
        if (map_get() != 0) {
            int l1 = location;
            int x = l1 % map_get()->lw;
            int l2 = location;
            int y = l2 / map_get()->lw;
            float v[11];
            v[0] = (float)(x - (map_get()->cw >> 1));
            v[1] = (float)(y - (map_get()->ch >> 1));
            v[2] = map_get()->f4a5210_call(x, y);
            g_5876d0.f469ae0(v);
            lom_cst(8, &(pos_x),  ((int)v[3]));
            lom_cst(8, &(pos_y),  ((int)v[4]));
            *(float *)&f08 = v[5];
        }
    }
}

__asm__(".weak_definition __ZTV4City");
