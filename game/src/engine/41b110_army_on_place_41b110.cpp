#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/maps/offmap228.h"

#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/uslot.h"
#include "../../include/lom/types/c_g11id.h"
extern int g_5557e8[], g_555808[];
extern float map_walk_height;
extern float g_54d440;
struct Ar41b;
struct Xf41b { void f469ae0(float *) __asm__("__ZN8G3DLight16light_offset_posEPf"); };
extern Xf41b g_5876d0;
struct Ar41b {
    virtual void v00() __asm__("__ZN4Self16army_dtor_419cd0Ej");
    virtual void v04() __asm__("__ZN5ArmyC6vslot1Eii");
    virtual void v08() __asm__("__ZN5ArmyC6vslot2Eii");
    virtual void v0c() __asm__("__ZN5ArmyC6vslot3EPi");
    virtual void v10() __asm__("__ZN7Holder66vslot4Elii");
    virtual void v14() __asm__("__ZN5ArmyC6vslot5Eiii");
    virtual void v18() __asm__("__ZN5ArmyC6vslot6Ei");
    virtual void v1c();
    char p04[4];
    char lom_gap_0[4]; float f08;
    char lom_gap_1[4]; int f0c;
    char lom_gap_2[4]; int f10;
    char lom_gap_3[4]; char p14[8];
    char lom_gap_4[8]; int pos;
    char lom_gap_5[4]; char p20[0xc];
    char lom_gap_6[12]; int f2c;
    char lom_gap_7[4]; unsigned fl;
    char lom_gap_8[4]; char p34[0x10];
    char lom_gap_9[16]; int dir;
    char lom_gap_10[4]; char p48[8];
    char lom_gap_11[8]; int cur;
    char lom_gap_12[4]; char p54[0x70];
    char lom_gap_13[104]; G11Id slots[1];
    Map *map_get() __asm__("__ZN4G9Ct7map_getEv");
    void f4f6760(int *) __asm__("__lom_abi_b167dd2d05");
    int f420580() __asm__("__ZN6ArmyQL18army_player_420580Ev");
    int f420620() __asm__("__ZN6ArmySl17army_slot0_420620Ev");
};
struct ArmyC : Ar41b {
    virtual void vslot7();
};
void ArmyC::vslot7()
{
    if (lom_cld(8, &f2c) == 0) return;
    if (map_get() == 0) return;
    int l1 = pos;
    int x = l1 % map_get()->lw;
    int l2 = pos;
    int y = l2 / map_get()->lw;
    struct Fr {
        int p[2];
        int pad[2];
        unsigned fb;
        unsigned fa;
        float o2[11];
        char lom_gap_0[4]; float v[11];
        char lom_gap_1[4]; float o1[11];
    } fr;
    f4f6760(fr.p);
    if ((fl & 0x10) && EF(int, 2192) < EF(int, 2196)) {
        int nx = g_5557e8[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5593064 + lom_ix(dir) * 4) - 5594944) / 4)] + x;
        int ny = g_555808[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5593096 + lom_ix(dir) * 4) - 5594976) / 4)] + y;
        if (f420580() == 0) map_get()->fn_4a6600_2(fr.o1, nx, ny);
        else map_get()->fn_4a6700(fr.o1, nx, ny, this);
        int ax = (int)(fr.o1[3]);
        int ay = (int)(fr.o1[4]);
        if (f420580() == 0 || f420620() != 0) map_get()->fn_4a6600_2(fr.o2, x, y);
        else map_get()->fn_4a6700(fr.o2, x, y, this);
        int n = EF(int, 2192);
        int d = EF(int, 2196);
        lom_cst(8, &(f0c),  (((int)(fr.o2[3]) - ax) * n / d + fr.p[0] + ax));
        lom_cst(8, &(f10),  (((int)(fr.o2[4]) - ay) * n / d + fr.p[1] + ay));
        f08 = (fr.o2[5] - fr.o1[5]) * n / d + fr.o1[5];
        if (((G11Id *)(USLOT(this, cur)))->f521e30() == 0) return;
        if (lom_cld(8, &EF(int, 2320)) == 0) return;
        float a = (float)EF(int, 2192);
        float D = (float)EF(int, 2196);
        int y0 = f10;
        fr.v[0] = (fr.o2[0] - fr.o1[0]) * a / D + fr.o1[0];
        fr.v[1] = (fr.o2[1] - fr.o1[1]) * a / D + fr.o1[1];
        fr.v[2] = EF(float, 2352) * a / D + EF(float, 2356);
        if (fr.v[2] < EF(float, 2344)) fr.v[2] = EF(float, 2344);
        else if (fr.v[2] > EF(float, 2348)) fr.v[2] = EF(float, 2348);
        if (f420580() != 0) {
                map_get()->map_get_loc_flags_xy(&fr.fa, nx, ny);
            map_get()->map_get_loc_flags_xy(&fr.fb, x, y);
            if ((fr.fa & 0x800000) && (fr.fb & 0x200000))
                fr.v[2] = (float)EF(int, 2192) / EF(int, 2196) * map_walk_height + fr.v[2];
            else if ((fr.fa & 0x200000) && (fr.fb & 0x800000))
                fr.v[2] = fr.v[2] - (float)EF(int, 2192) / EF(int, 2196) * map_walk_height;
            else if ((fr.fa & 0x200000) && (fr.fb & 0x200000))
                fr.v[2] = fr.v[2] + map_walk_height;
        }
        g_5876d0.f469ae0(fr.v);
        lom_cst(8, &(f10),  ((int)(fr.v[4]) + fr.p[1]));
        f08 = fr.v[5];
        EF(int, 2328) = y0 - f10;
    } else {
        if (f420580() == 0 || f420620() != 0) map_get()->fn_4a6600_2(fr.o2, x, y);
        else map_get()->fn_4a6700(fr.o2, x, y, this);
        lom_cst(8, &(f0c),  ((int)(fr.o2[3]) + fr.p[0]));
        lom_cst(8, &(f10),  ((int)(fr.o2[4]) + fr.p[1]));
        f08 = fr.o2[5];
        if ((fl & 0x100) != 0) f08 = fr.o2[5] - g_54d440;
        if (((G11Id *)(USLOT(this, cur)))->f521e30() == 0) return;
        if (lom_cld(8, &EF(int, 2320)) == 0) return;
        fr.o2[2] = EF(float, 2356);
        int y0 = f10;
        g_5876d0.f469ae0(fr.o2);
        lom_cst(8, &(f10),  ((int)(fr.o2[4]) + fr.p[1]));
        EF(int, 2328) = y0 - f10;
    }
}

__asm__(".weak_definition __ZTV5ArmyC");
