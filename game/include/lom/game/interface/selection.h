#pragma once
struct __attribute__((aligned(8))) G2BSelSlot {
    char p[0x4c];
    int unit_is_leader() __asm__("__ZN5G12Sl14unit_is_leaderEv");
    void * f529180() __asm__("__ZN5G12Sl7f529180Ev");
    int f4e8bc0() __asm__("__ZN4G9En7f4e8bc0Ev");
char lom_gap_0[44]; };
struct __attribute__((aligned(8))) G2BSelArmy {
    char p00[0x4c];
    char lom_gap_0[76]; int n;
    char lom_gap_1[4]; char p50[0xc4 - 0x50];
    char lom_gap_2[108]; G2BSelSlot slots[1];
    int f416a30() __asm__("__ZN5ArmyH14army_tu_416a30Ev");
};
struct __attribute__((aligned(8))) G2BSelEnt {
    char p00[4];
    char lom_gap_0[4]; int cls;
    char lom_gap_1[4]; char p08[0x1c - 8];
    char lom_gap_2[20]; int f1c;
    char lom_gap_3[4]; char p20[0x28 - 0x20];
    char lom_gap_4[8]; int id;
    char lom_gap_5[4]; char p2c[4];
    char lom_gap_6[4]; unsigned flags;
    char lom_gap_7[4]; char p34[0x56 - 0x34];
    char lom_gap_8[32]; short f56;
    int f421880(unsigned) __asm__("__ZN4Self21army_partial_strengthEi");
    int f51c170() __asm__("__ZN5G11Ch10chk_51c170Ev");
    int f420890(int) __asm__("__ZN4Self14army_tu_420890Ei");
};
struct G2BSelTab {
    G2BSelEnt *f4f6000(int) __asm__("__ZN11EntityTable3getEi");
    G2BSelEnt *f4fbed0(G2BSelEnt *) __asm__("__ZN5G10Ls22entity_table_next_armyEP5G10Fe");
};
namespace g2bs_ns { extern G2BSelTab map_entity_table; }
using namespace g2bs_ns;
struct G2BSelState {
    G2BSelEnt *f482ac0(int, int) __asm__("__ZN9GameState4findEii");
};
namespace g2bs_ns { extern G2BSelState g_5aa12c; }
using namespace g2bs_ns;
struct G2BSel {
    char p00[0x48];
    char lom_gap_0[8]; int owner;
    char p4c[4];
    unsigned flags;
    char p54[0x68 - 0x54];
    int loc;
    char lom_gap_1[4]; char p6c[0x10c - 0x6c];
    char lom_gap_2[16]; int *recs;
    int nrecs;
    int cap;
    unsigned f437680(G2BSelArmy *);
    unsigned f4373e0(G2BSelEnt *, unsigned *);
    int f437760();
};
