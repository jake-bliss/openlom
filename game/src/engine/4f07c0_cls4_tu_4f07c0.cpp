#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap230.h"

#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/uslot.h"
#ifdef __LP64__
#define LOM_SLOTID(a, j) (*(int *)((char *)(a) + LOM_USLOTF(j, 0xe4)))
#else
#define LOM_SLOTID(a, j) ((a)[((j) + 3) * 0x13])
#endif
struct G4f07c0 {
    Entity *lookup(int id, int mask) __asm__("__ZN9GameState11lookup_armyEii");
    void m(void *) __asm__("__lom_abi_82e29c118f");
};
struct __attribute__((aligned(8))) R4f07c0 {
    char p[0xc];
    char lom_gap_0[12]; int f0c; char lom_gap_1[4]; int  f10; char lom_gap_2[4]; int  f14; char lom_gap_3[4]; int  f18; char lom_gap_4[4]; int  f1c; char lom_gap_5[4]; int  f20; char lom_gap_6[4]; int  f24; char lom_gap_7[4]; int  f28; char lom_gap_8[4]; int  f2c; char lom_gap_9[4]; int  f30; char lom_gap_10[4]; int  f34;
};
struct __attribute__((aligned(8))) T4f07c0 {
    char p[0x25644];
    char lom_gap_0[1764]; G4f07c0 g;
    int cls4_tu_4f07c0(R4f07c0 *r);
};
int T4f07c0::cls4_tu_4f07c0(R4f07c0 *r)
{
    int *a = (int *)g.lookup(r->f0c, 0x2f);
    if (a != 0 && r->f14 >= 0 && r->f14 < LOM_UCOUNT(a))
        lom_cst ( 8 , & ( r->f18 ) , ( ( ( { static char lom_h ; if ( ! lom_h ) { lom_h = 1 ; lom_refused ( "src/eng/4f07c0_cls4_tu_4f07c0.cpp:25: rd: integer of unknown width: some slots here are pointers" ) ; } } ) , LOM_SLOTID(a, r->f14)) ) ) ;
    a = (int *)g.lookup(r->f24, 0x2f);
    if (a != 0 && r->f28 >= 0 && r->f28 < LOM_UCOUNT(a))
        lom_cst ( 8 , & ( r->f34 ) , ( ( ( { static char lom_h ; if ( ! lom_h ) { lom_h = 1 ; lom_refused ( "src/eng/4f07c0_cls4_tu_4f07c0.cpp:28: rd: integer of unknown width: some slots here are pointers" ) ; } } ) , LOM_SLOTID(a, r->f28)) ) ) ;
    g.m(r);
    return 1;
}
