#define LOM_BIND_0 __asm__("__ZN7T452c2016city_scalar_dtorEj")
#define LOM_BIND_1 __asm__("__ZN4City6vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN7Holder66vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN4City6vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN4City6vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN4City6vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN4City6vslot7Ev")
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
struct Sub8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual int v8(void *fp);
};
void __cdecl f452f30(void *self, void *fp) __asm__("__Z19city_mod_list_writeP5P452fPv");
#ifdef __LP64__
extern void (*lom_city_image)(void *, int *);
#endif
struct City : PathMark {
    Entity *city_army;
    int owner;
    virtual int vslot8(void *fp);
};
int City::vslot8(void *fp)
{LOM_UNSHIFTED("src/eng/451610_city_write_451610.cpp: view parted base: T:T451610@src/eng/451610_city_write_451610.cpp + 0x0 as T:Entity@src/eng/451610_city_write_451610.cpp");
    PathMark::write(fp);
    int v = 0x2fc;
    eng_fwrite(&v, 4, 1, fp);
#ifdef __LP64__
    {
        int img[0x2fc / 4];
        lom_city_image(this, img);
        eng_fwrite(img, 0x2fc, 1, fp);
    }
#else
    eng_fwrite((char *)this + 0x48, 0x2fc, 1, fp);
#endif
    int has = city_army != 0;
    eng_fwrite(&has, 4, 1, fp);
    if (has)
        ((Sub8 *)city_army)->v8(fp);
    f452f30(this, fp);
    return 1;
}

__asm__(".weak_definition __ZTV4City");
