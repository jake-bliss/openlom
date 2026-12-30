extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g5pktd.h"
struct __attribute__((aligned(8))) S405070 {
    int f0; char lom_gap_0[4]; int  f4; char lom_gap_1[4]; int  f8; char lom_gap_2[4]; int  fc;
    char lom_gap_3[4]; char p10[0x24 - 0x10];
    char lom_gap_4[20]; int f24;
    char lom_gap_5[4]; char p28[0x3c - 0x28];
char lom_gap_6[20]; };
#pragma pack(push, 1)
struct M405070 : G5PktD {
    char p00[0x15];
    int a;
    int b;
    int c;
    int d;
    char e;
    S405070 body;
    char tail[0x108 - 0x26 - 0x3c];
};
#pragma pack(pop)
struct Q405070 {
    void f489b70(M405070 *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
void __stdcall spell_send_cast_command(S405070 *s)
{LOM_UNSHIFTED("src/eng/405070_spell_send_cast_command.cpp: layout of M405070: record with pointers at an unaligned offset of a packed message");
    M405070 m;
    m.packet_init_with_type(0x44);
    m.b = 0x16;
    m.e = 0;
    m.a = lom_cld(8, &(s->f24));
    m.c = lom_cld(8, &(s->fc));
    m.d = lom_cld(8, &(s->f4));
    m.body = *s;
    ((Q405070 *)&g_584ae8)->f489b70(&m);
}
