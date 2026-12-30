#define LOM_BIND_0 __asm__("__ZN4Self20building_scalar_dtorEj")
#define LOM_BIND_1 __asm__("__ZN7Holder66vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN7Holder66vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN7Holder66vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN5BldgC6vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN5BldgC6vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN5BldgC6vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN7Holder66vslot7Ev")
#define LOM_BIND_8 __asm__("__ZN5BldgC6vslot8EPv")
#define LOM_BIND_9 __asm__("__ZN5BldgC6vslot9EPv")
#define LOM_BIND_10 __asm__("__ZN7Holder67vslot10El")
#define LOM_BIND_12 __asm__("__ZN5BldgC7vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN5BldgC7vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN5BldgC7vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN5BldgC7vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN7Holder67vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN7Holder67vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN5BldgC7vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/types/bldg_unit.h"
struct R {
    int a() __asm__("__ZN7B43be8014bldg_tu_43be80Ev");
};
struct G {
    R *a(int, int, int, int) __asm__("__ZN4Self14bldg_tu_43c360Eiiii");
};
extern G g_5cd310;
struct Self : BldgUnit {
    void c(int) __asm__("__ZN7Q4f5a909fn_4f5a90Ei");
    void d(int) __asm__("__ZN6Holder1fEi$51f95caa");
};
struct BldgC : Self {
    virtual void vslot11();
};
void BldgC::vslot11()
{
    int v = f58;
    if (v < 0x11 || v > 0x14) {
        R *r = g_5cd310.a(f54, f56, v, f5c);
        if (!r) {
            c(-1);
            return;
        }
        c(r->a());
        d(f50);
        on_place();
    }
}

__asm__(".weak_definition __ZTV5BldgC");
