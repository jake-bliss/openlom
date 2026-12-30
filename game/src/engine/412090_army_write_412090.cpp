#define LOM_BIND_0 __asm__("__ZN4Self16army_dtor_419cd0Ej")
#define LOM_BIND_1 __asm__("__ZN5ArmyC6vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN5ArmyC6vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN5ArmyC6vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN5ArmyC6vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN5ArmyC6vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN5ArmyC6vslot7Ev")
#define LOM_BIND_9 __asm__("__ZN5ArmyC6vslot9EPv")
#define LOM_BIND_10 __asm__("__ZN5ArmyC7vslot10El")
#define LOM_BIND_11 __asm__("__ZN5ArmyC7vslot11Ev")
#define LOM_BIND_12 __asm__("__ZN5ArmyC7vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN5ArmyC7vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN5ArmyC7vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN5ArmyC7vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN5ArmyC7vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN5ArmyC7vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN5ArmyC7vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/units/unit_classes.h"
extern char path_step_pool[];
extern "C" int f539660(void *, int, int, void *);
struct Slot {
    void f524c20(void *) __asm__("__ZN4Self14unit_save_slotEPi");
};
struct Wk {
    void f4279d0(int, void *) __asm__("__ZN3Buf19path_pool_save_pathEiPv");
};
struct ArmyH : ArmyA {
    void f4f6a80(void *) __asm__("__ZN8PathMark5writeEPv");
};
struct ArmyC : ArmyH {
    virtual int vslot8(void *fp);
};
#define W(o, n) f539660((char *)this + (o), n, 1, fp)
int ArmyC::vslot8(void *fp)
{
    f4f6a80(fp);
    W(136, 4);
    W(144, 4);
    int *cnt = (int *)((char *)this + (152));
    f539660(cnt, 4, 1, fp);
    W(160, 4);
    int i = 0;
#ifdef __LP64__
    for (i = 0; i < *cnt && i < 15; i++)
        ((Slot *)&slots[i])->f524c20(fp);
#else
    if (*cnt > 0) {
        char *p = (char *)this + 0xc4;
        do {
            ((Slot *)p)->f524c20(fp);
            i++;
            p += 0x4c;
        } while (i < PF(this, int, 0x4c));
    }
#endif
    W(2192, 4);
    W(2196, 4);
    W(2200, 4);
    W(2204, 4);
    ((Wk *)&path_step_pool)->f4279d0(PF(this, int, 2184), fp);
    W(168, 4);
    W(176, 4);
    W(192, 4);
#ifdef __LP64__
    {
        int img[0x58 / 4];
        for (int i = 0; i < 0x58 / 4; i++)
            img[i] = (LOM_UNSHIFTED("src/eng/412090_army_write_412090.cpp:51: rd: integer of unknown width: some slots here are pointers"), *(int *)((char *)this + (200) + (lom_cm(lom_offmap230_v, lom_offmap230_s, 230, 104 + lom_ix(i * 4)) - 200)));
        if ((img[0] == 0xe || img[0] == 0xf) && (signed char)(img[7] >> 8) > 0)
            __builtin_memcpy(&img[7], (char *)this + (256), 60);
        f539660(img, 0x58, 1, fp);
    }
#else
    W(0x68, 0x58);
#endif
    W(2208, 4);
    W(2212, 4);
    W(2368, 4);
    W(2376, 4);
    W(2380, 4);
    W(2384, 4);
    W(2388, 4);
    W(2392, 4);
    W(2400, 4);
    W(2404, 1);
    W(2396, 1);
    return 1;
}

__asm__(".weak_definition __ZTV5ArmyC");
