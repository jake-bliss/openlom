#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) T47cdd0 {
    char p[0x44];
    char lom_gap_0[68]; int f44; char lom_gap_1[4]; int  f48; char lom_gap_2[4]; int  f4c;
    char q[0x64 - 0x50];
    int f64[2]; int  f6c; int  f70; int  f74; int  f78; int  f7c; int  f80;
    int br(void *fp) __asm__("__ZN8PathMark4readEPv");
    int follower_load_fields(void *fp);
};
int T47cdd0::follower_load_fields(void *fp)
{LOM_UNSHIFTED("src/eng/47cdd0_follower_load_fields.cpp: view parted type: T:T47cdd0@src/eng/47cdd0_follower_load_fields.cpp + 0x0 as T:Entity@src/eng/47cdd0_follower_load_fields.cpp");
    br(fp);
#ifdef __LP64__
    int f44v;
    eng_fread(&f44v, 4, 1, fp);
    ((Entity *)this)->city_army = (Entity *)(long)f44v;
#else
    eng_fread(&f44, 4, 1, fp);
#endif
    (LOM_UNSHIFTED("src/eng/47cdd0_follower_load_fields.cpp:20: io: file image of 4 bytes holds pointers (8 native)"), eng_fread(&f48, 4, 1, fp));
    eng_fread(&f4c, 4, 1, fp);
    eng_fread(f64, 8, 1, fp);
    eng_fread(&f6c, 4, 1, fp);
    eng_fread(&f70, 4, 1, fp);
    eng_fread(&f74, 4, 1, fp);
    eng_fread(&f78, 4, 1, fp);
    eng_fread(&f7c, 4, 1, fp);
    eng_fread(&f80, 4, 1, fp);
    return 1;
}
