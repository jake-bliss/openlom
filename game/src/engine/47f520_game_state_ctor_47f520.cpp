#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);
#include "../../include/lom/direct.h"
#pragma intrinsic(strcpy)
extern "C" char *strcpy(char *, const char *);
extern int surface_memory_bytes;
extern int g_5d3344;
extern int next_object_uid;
struct __attribute__((aligned(8))) E1M0 { char b[0x14]; E1M0() __asm__("__ZN8G2rSpTabC1Ev"); ~E1M0() __asm__("__lom_thisret___ZN5G7Fr87f4af520Ev"); };
struct __attribute__((aligned(8))) E1M1 { char b[0x6c]; E1M1() __asm__("__ZN7G5Slot2C1Ev"); ~E1M1() __asm__("__lom_thisret___Z15ui_thunk_49a210Pv"); char lom_gap_0[92]; };
struct __attribute__((aligned(8))) E1M2 { char b[0x4b8]; E1M2() __asm__("__ZN4G7ClC1Ev"); ~E1M2() __asm__("__ZN4G7ClD1Ev"); char lom_gap_0[616]; };
struct __attribute__((aligned(8))) E1M3 { char b[0x20]; void finit() __asm__("__ZN4G6Pl20surface_clear_fieldsEv"); E1M3() { surface_memory_bytes = surface_memory_bytes + 0x20; finit(); } ~E1M3() __asm__("__lom_thisret___ZN12J1Surf4717a07f4717a0Ev");
#ifdef __LP64__
                    
#endif
char lom_gap_0[32]; };
struct __attribute__((aligned(8))) E1M4 { char b[0x28]; void finit() __asm__("__ZN4G6Pl20surface_clear_fieldsEv"); E1M4() { surface_memory_bytes = surface_memory_bytes + 0x20; finit(); } ~E1M4() __asm__("__lom_thisret___ZN12J1Surf4717a07f4717a0Ev");
#ifdef __LP64__
                   
#endif
char lom_gap_0[32]; };
struct __attribute__((aligned(8))) E1M5 { char b[0x30]; void finit() __asm__("__ZN4G6Pl20surface_clear_fieldsEv"); E1M5() { surface_memory_bytes = surface_memory_bytes + 0x20; finit(); } ~E1M5() __asm__("__lom_thisret___ZN12J1Surf4717a07f4717a0Ev"); char lom_gap_0[32]; };
struct __attribute__((aligned(8))) E1M6 { char b[0x5dc]; E1M6() __asm__("__ZN5ArmyCC1Ev"); ~E1M6() __asm__("__ZN5ArmyCD1Ev"); char lom_gap_0[916]; };
struct __attribute__((aligned(8))) E1M7 { char b[0xc98]; E1M7() __asm__("__ZN11G1DArmyPairC1Ev"); ~E1M7() __asm__("__ZN11G1DArmyPairD1Ev"); char lom_gap_0[1864]; };
struct __attribute__((aligned(8))) E1M8 { char b[0x70]; E1M8() __asm__("__ZN5G2rSlC1Ev"); ~E1M8() __asm__("__lom_thisret___Z7op_noopP10GameScript"); char lom_gap_0[88]; };
struct __attribute__((aligned(8))) E1M9 { char b[0x308]; E1M9() __asm__("__ZN4G7MpC1Ev"); ~E1M9() __asm__("__ZN4G7MpD1Ev"); char lom_gap_0[368]; };
struct E1Mq { char b[0x20c]; E1Mq() __asm__("__lom_thisret___ZN4G9Fl7f4c8f80Ev"); };
struct __attribute__((aligned(8))) E1M10 { char b[0xc]; E1M10() __asm__("__lom_thisret___ZN6G12Set7f526170Ev"); ~E1M10() __asm__("__lom_thisret___ZN5G10T016jmp_thunk_4f0050Ev"); char lom_gap_0[12]; };
struct __attribute__((aligned(8))) E1M11 { char b[0x14]; E1M11() __asm__("__lom_thisret___ZN4G1BT21time_list_init_40b3d0Ev"); ~E1M11() __asm__("__lom_thisret___ZN4G1BT21time_list_free_40b3f0Ev"); char lom_gap_0[12]; };
struct __attribute__((aligned(8))) E1M11b { char b[0x14]; E1M11b() __asm__("__lom_thisret___ZN4G1BT21time_list_init_40b3d0Ev"); ~E1M11b() __asm__("__lom_thisret___ZN4G1BT21time_list_free_40be50Ev"); char lom_gap_0[12]; };
struct __attribute__((aligned(8))) E1M12 { char b[0x10]; E1M12() __asm__("__lom_thisret___ZN4G1BT21time_list_init_40c7a0Ev"); ~E1M12() __asm__("__lom_thisret___ZN4G1BT21time_list_free_40c7b0Ev"); char lom_gap_0[8]; };
struct __attribute__((aligned(8))) E1M12b { char b[0x10]; E1M12b() __asm__("__lom_thisret___ZN4G1BT21time_list_init_40c7a0Ev"); ~E1M12b() __asm__("__lom_thisret___ZN8G1CListA7f40d580Ev"); char lom_gap_0[8]; };
struct __attribute__((aligned(8))) E1M12c { char b[0x10]; E1M12c() __asm__("__lom_thisret___ZN4G1BT21time_list_init_40c7a0Ev"); ~E1M12c() __asm__("__lom_thisret___ZN8G1CListB7f40e040Ev"); char lom_gap_0[8]; };
struct __attribute__((aligned(8))) E1M13 { char b[0xc]; E1M13() __asm__("__lom_thisret___ZN4G8Pa7f4c3990Ev"); ~E1M13() __asm__("__lom_thisret___ZN8G1CListC7f40ef60Ev"); char lom_gap_0[12]; };
struct __attribute__((aligned(8))) E1M14 { char b[0x20]; E1M14() __asm__("__ZN4G8AxC1Ev"); ~E1M14() __asm__("__lom_thisret___ZN4G8Ar7f4c3c80Ev"); char lom_gap_0[16]; };
struct __attribute__((aligned(8))) E1M15 { char b[0x8]; E1M15() __asm__("__lom_thisret___ZN4G9Nl7f4ef2c0Ev"); ~E1M15() __asm__("__ZN7G1CRunsD1Ev"); void path_pool_alloc(int a) __asm__("__ZN7G1CRuns15path_pool_allocEi"); char lom_gap_0[8]; };
struct __attribute__((aligned(8))) E1M16 { char b[0x1dc]; E1M16() __asm__("__ZN5G9TmCC1Ev"); ~E1M16() __asm__("__ZN5G9TmCD1Ev"); char lom_gap_0[36]; };
struct __attribute__((aligned(8))) E1M17 { char b[0x88]; E1M17() __asm__("__ZN5G4CLQC1Ev"); ~E1M17() __asm__("__ZN5G4CLQD1Ev"); char lom_gap_0[40]; };
struct __attribute__((aligned(8))) E1M18 { char b[0x50]; E1M18() __asm__("__lom_thisret___ZN4G9Bx7f4ecc80Ev"); ~E1M18() __asm__("__lom_thisret___Z7op_noopP10GameScript"); char lom_gap_0[64]; };
struct __attribute__((aligned(8))) E1M19 { char b[0xc8]; E1M19() __asm__("__ZN5G7Ui4C1Ev"); ~E1M19() __asm__("__ZN5G7Ui4D1Ev"); char lom_gap_0[128]; };
struct __attribute__((aligned(8))) E1M20 { char b[0x118]; E1M20() __asm__("__ZN6G2BNetC1Ev"); ~E1M20() __asm__("__ZN6G2BNetD1Ev"); char lom_gap_0[32]; };
struct __attribute__((aligned(8))) E1M15b { char b[0x198]; E1M15b() __asm__("__lom_thisret___ZN4G9Nl7f4ef2c0Ev"); ~E1M15b() __asm__("__lom_thisret___ZN4G9Nl7f4ef2d0Ev"); char lom_gap_0[8]; };
struct __attribute__((aligned(8))) E1M21 { char b[0x4]; E1M21() __asm__("__lom_thisret___ZN4G12L7f52b240Ev"); ~E1M21() __asm__("__lom_thisret___ZN5E4Th112thunk_52b250Ev"); };
struct __attribute__((aligned(8))) E1Pe {
    char b[0x1d84];
    E1Pe() __asm__("__ZN5G8TnDC1Ev");
    ~E1Pe() __asm__("__ZN5G8TnDD1Ev");
    void f4bbf80(int a, int b, int c) __asm__("__ZN4G8Tn7f4bbf80Eiii");
char lom_gap_0[828]; };
struct __attribute__((aligned(8))) E1Ar {
    char b[0x18];
    E1Ar() __asm__("__ZN8G1CNodeTC1Ev");
    ~E1Ar() __asm__("__lom_thisret___Z18dec_counter_489950v");
char lom_gap_0[8]; };
struct __attribute__((aligned(8))) E1Gs {
    char g0[0xb0];
    char lom_gap_0[128]; E1M0 m0;
    E1M1 m1;
    E1M2 m2;
    E1M3 m3;
    E1M4 m4;
    E1M5 m5;
    E1M6 m6_0;
    E1M6 m6_1;
    E1M6 m6_2;
    E1M6 m6_3;
    E1M6 m6_4;
    E1M6 m6_5;
    E1M6 m6_6;
    E1M6 m6_7;
    E1M6 m6_8;
    char g1[0x8];
    char lom_gap_1[8]; E1M7 m7;
    E1M8 m8;
    E1M9 m9;
    E1Mq mq;
    E1M10 m10;
    E1M11 m11;
    E1M11b m11b;
    E1M12 m12;
    E1M12b m12b;
    E1M12c m12c;
    E1M13 m13;
    E1M14 m14;
    E1M15 m15;
    E1M16 m16;
    char g2[0xb4];
    char lom_gap_2[28]; E1Pe pl[16];
    char g3[0x14];
    char lom_gap_3[12]; E1M17 m17;
    E1M18 m18;
    E1M19 m19;
    E1Ar ar[0x14];
    char g4[0x174];
    E1M20 m20;
    E1M15b m15b;
    E1M21 m21;
    char tail[0x23198 - 0x23064];
    E1Gs();
    void f4896c0() __asm__("__ZN6G5GsAP19reserved_ints_clearEv");
char lom_gap_4[12]; };


E1Gs::E1Gs()
{
    m15.path_pool_alloc(200000);
    *(int *)((char *)this + (166404)) = 100;
    lom_cst ( 8 , & ( *(int *)((char *)this + ( 166408) ) ) , ( GetTickCount()) ) ;
    lom_cst(8, &(*(int *)((char *)this + (29592))),  (0));
    lom_cst(8, &(*(int *)((char *)this + (29600))),  (0));
    *(int *)((char *)this + (32140)) = 0;
    *(int *)((char *)this + (32148)) = 0x500;
    *(int *)((char *)this + (32152)) = 0x300;
    *(int *)((char *)this + (32156)) = 0xc;
    *(int *)((char *)this + (32160)) = 0x12;
    *(int *)((char *)this + 0x4) = 0;
    *(int *)((char *)this + (2556)) = 2;
    E1Pe *pp = pl;
    int i = 0;
    do {
        pp->f4bbf80(i, -1, -1);
        i++;
        pp++;
    } while (i < 0x10);
    strcpy((char *)this + (30764), "TILES.TIL");
    strcpy((char *)this + (31024), "TILES.TIL");
    lom_cst(8, &(*(int *)((char *)this + (166424))),  (0));
    lom_cst(8, &(*(int *)((char *)this + (166416))),  (0));
    *(int *)((char *)this + (32248)) = 0;
    *(int *)((char *)this + (166748)) = 0;
    *(int *)((char *)this + (32048)) = 1;
    *(int *)((char *)this + (32052)) = 0;
    *(int *)((char *)this + (32064)) = 0;
    *(int *)((char *)this + (32080)) = 1;
    *(int *)((char *)this + 0x28) = 0;
    *(int *)((char *)this + 0x18) = 0x37;
    *(int *)((char *)this + 0x1c) = 0x5a;
    *(int *)((char *)this + 0x20) = 0x5a;
    *(int *)((char *)this + 0x24) = 0x37;
    *(int *)((char *)this + (32168)) = 0xfa;
    *(int *)((char *)this + (32176)) = 0;
    *(int *)((char *)this + (32180)) = -1;
    *(int *)((char *)this + (32184)) = 0;
    *(int *)((char *)this + (167720)) = 0;
    *(int *)((char *)this + (167724)) = -1;
    *(int *)((char *)this + (168088)) = -1;
    lom_cst(8, &(*(int *)((char *)this + (2720))),  (0));
    lom_cst(8, &(*(int *)((char *)this + (5136))),  (0));
    *(int *)((char *)this + (32212)) = 0;
    *(int *)((char *)this + (32220)) = 0;
    *(int *)((char *)this + (32224)) = 0;
    lom_cst(8, &(*(int *)((char *)this + (168832))),  (0));
    g_5d3344 = 0;
    next_object_uid = 0;
    *(int *)((char *)this + (2344)) = 0;
    *(int *)((char *)this + (32232)) = 0;
    *(int *)((char *)this + (520)) = 0;
    *(int *)((char *)this + (524)) = 1;
    lom_cst(8, &(*(int *)((char *)this + (24312))),  (-1));
    lom_cst(8, &(*(int *)((char *)this + (24320))),  (-1));
    lom_cst(8, &(*(int *)((char *)this + (248))),  (0));
    *(int *)((char *)this + (240)) = -1;
    *(int *)((char *)this + (288)) = 600000;
    int *zp = (int *)((char *)this + (32084));
    for (int k = 8; k != 0; k--) {
        *zp = 0;
        zp++;
    }
    *(int *)((char *)this + (29408)) = 0;
    *(int *)((char *)this + (32116)) = 0;
    *(int *)((char *)this + (32120)) = 0;
    *(int *)((char *)this + (32124)) = 0;
    *(int *)((char *)this + (32136)) = 0;
    *(int *)((char *)this + (292)) = 2;
    *(int *)((char *)this + (296)) = 0x42340000;
    *(int *)((char *)this + (31504)) = 0;
    *(int *)((char *)this + (29340)) = 0;
    *(int *)((char *)this + (29344)) = 0;
    *(int *)((char *)this + (29348)) = 0;
    *(int *)((char *)this + (29352)) = -1;
    *(int *)((char *)this + (29356)) = 0;
    lom_cst(8, &(*(int *)((char *)this + (29376))),  (0));
    *(short *)((char *)this + (168888)) = -1;
    *(int *)((char *)this + (168940)) = -1;
    f4896c0();
    *(int *)((char *)this + (169144)) = 1;
}
