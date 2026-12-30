#define LOM_BIND_0 __asm__("__ZN7T4b020019missile_scalar_dtorEj")
#define LOM_BIND_1 __asm__("__ZN7Holder66vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN7Holder66vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN4Cls96vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN4Cls96vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN4Cls96vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN4Cls96vslot7Ev")
#define LOM_BIND_10 __asm__("__ZN4Cls97vslot10El")
#define LOM_BIND_11 __asm__("__ZN4Cls97vslot11Ev")
#define LOM_BIND_12 __asm__("__ZN4Cls97vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN7Holder67vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN7Holder67vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN7Holder67vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN7Holder67vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN7Holder67vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN7Holder67vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
struct Cls9 : PathMark {
    virtual int vslot8(void *fp);
};
int Cls9::vslot8(void *fp)
{
    PathMark::write(fp);
    eng_fwrite(&PF(this, int, 136), 1, 0x5c, fp);
    eng_fwrite(&PF(this, int, 228), 1, 4, fp);
    eng_fwrite(&PF(this, int, 232), 1, 4, fp);
    eng_fwrite(&PF(this, int, 236), 1, 4, fp);
    eng_fwrite(&PF(this, int, 240), 1, 4, fp);
    eng_fwrite(&PF(this, int, 244), 1, 4, fp);
    eng_fwrite(&PF(this, int, 248), 1, 4, fp);
    eng_fwrite(&PF(this, int, 252), 1, 4, fp);
    eng_fwrite(&PF(this, int, 256), 1, 4, fp);
    eng_fwrite(&PF(this, int, 260), 1, 4, fp);
    eng_fwrite(&PF(this, int, 264), 1, 4, fp);
    return 1;
}

__asm__(".weak_definition __ZTV4Cls9");
