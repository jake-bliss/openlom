#define LOM_BIND_0 __asm__("__ZN7T51139028tsprite_scalar_deleting_dtorEj")
#define LOM_BIND_1 __asm__("__ZN7Holder66vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN7Holder66vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN7Holder66vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN5Cls506vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN7Holder66vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN7Holder66vslot7Ev")
#define LOM_BIND_10 __asm__("__ZN5Cls507vslot10El")
#define LOM_BIND_11 __asm__("__ZN5Cls507vslot11Ev")
#define LOM_BIND_12 __asm__("__ZN5Cls507vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN5Cls507vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN5Cls507vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN5Cls507vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN7Holder67vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN7Holder67vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN5Cls507vslot19Ev")
#include "../../include/lom/unit.h"
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/types/terrain_sprite.h"
struct Cls50 : PathMark {
    virtual int vslot8(void *fp);
};
int Cls50::vslot8(void *fp)
{
    PathMark::write(fp);
    ( ( { static char lom_h ; if ( ! lom_h ) { lom_h = 1 ; lom_refused ( "src/eng/50d930_tsprite_write_50d930.cpp:10: io: file image of 4 bytes holds pointers (8 native)" ) ; } } ) , eng_fwrite(&tspr(this).f48, 4, 1, fp)) ;
    eng_fwrite(&tspr(this).f4c, 1, 1, fp);
    eng_fwrite(&tspr(this).f4d, 1, 1, fp);
    ( ( { static char lom_h ; if ( ! lom_h ) { lom_h = 1 ; lom_refused ( "src/eng/50d930_tsprite_write_50d930.cpp:13: io: file image of 4 bytes holds pointers (8 native)" ) ; } } ) , eng_fwrite(&tspr(this).f54, 4, 1, fp)) ;
    int flag = PF(this, Entity *, 176) != 0;
    eng_fwrite(&flag, 4, 1, fp);
    if (PF(this, Entity *, 176) != 0)
        PF(this, Entity *, 176)->write(fp);
    ( ( { static char lom_h ; if ( ! lom_h ) { lom_h = 1 ; lom_refused ( "src/eng/50d930_tsprite_write_50d930.cpp:18: io: file image of 4 bytes holds pointers (8 native)" ) ; } } ) , eng_fwrite(&tspr(this).f5c, 4, 1, fp)) ;
    eng_fwrite(&tspr(this).f44, 1, 1, fp);
    ( ( { static char lom_h ; if ( ! lom_h ) { lom_h = 1 ; lom_refused ( "src/eng/50d930_tsprite_write_50d930.cpp:20: io: file image of 2 bytes holds pointers (6 native)" ) ; } } ) , eng_fwrite(&tspr(this).f4e, 2, 1, fp)) ;
    SpEl *arr = tspr(this).f50;
    for (int i = 0; i < tspr(this).f4e; i++) {
        eng_fwrite(&arr[i].a, 4, 1, fp);
        eng_fwrite(&arr[i].b, 4, 1, fp);
        flag = arr[i].c != 0;
        eng_fwrite(&flag, 4, 1, fp);
        if (flag != 0)
            ((Entity *)arr[i].c)->write(fp);
    }
    return 1;
}

__asm__(".weak_definition __ZTV5Cls50");
