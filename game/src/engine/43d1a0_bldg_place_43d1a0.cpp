#define LOM_BIND_0 __asm__("__ZN4Self20building_scalar_dtorEj")
#define LOM_BIND_1 __asm__("__ZN7Holder66vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN7Holder66vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN7Holder66vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN5BldgC6vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN5BldgC6vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN5BldgC6vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN7Holder66vslot7Ev")
#define LOM_BIND_8 __asm__("__ZN5BldgC6vslot8EPv")
#define LOM_BIND_10 __asm__("__ZN7Holder67vslot10El")
#define LOM_BIND_11 __asm__("__ZN5BldgC7vslot11Ev")
#define LOM_BIND_12 __asm__("__ZN5BldgC7vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN5BldgC7vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN5BldgC7vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN5BldgC7vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN7Holder67vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN7Holder67vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN5BldgC7vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
extern Map g_5ae958;
struct Self : Entity {
    int c(int);
};
struct BldgC : Self {
    virtual int vslot9(void *fp);
};
#ifdef __LP64__
extern "C" int lom_bldgc_read(void *self, void *fp) __asm__("__ZN5BldgC4readEPv");
#endif
int BldgC::vslot9(void *fp)
{LOM_UNSHIFTED("src/eng/43d1a0_bldg_place_43d1a0.cpp: view parted base: T:Self@src/eng/43d1a0_bldg_place_43d1a0.cpp + 0x0 as T:Entity@src/eng/43d1a0_bldg_place_43d1a0.cpp");
#ifdef __LP64__
    if (!lom_bldgc_read(this, fp))
#else
    if (!c((int)fp))
#endif
        return 0;
    g_5ae958.insert_entity(this, location);
    return 1;
}

__asm__(".weak_definition __ZTV5BldgC");
