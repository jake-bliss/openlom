#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g5pktd.h"
#include "../../include/lom/lp64.h"
#pragma pack(push, 1)
struct M4511f0 : G5PktD {
    char p00[4];
    char type;
    char p05[0x10];
    int a;
    int b;
    int c;
    int d;
    int e;
    char tail[0x108 - 0x29];
};
#pragma pack(pop)
struct Q4511f0 {
    int f489b70(M4511f0 *m) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
#ifdef __LP64__
    int net_send_set_city_data(int a1, int a2, int a3, int a4, lom_iptr a5);
#else
    int net_send_set_city_data(int a1, int a2, int a3, int a4, int a5);
#endif
    int f451150(int a, int s);
};
int __cdecl f4d5c80(int, int) __asm__("__Z25script_tag_is_exec_objecti");
#ifdef __LP64__
extern void __stdcall net_send_set_city_name(int a, const char *s);
#endif
#ifdef __LP64__
int Q4511f0::net_send_set_city_data(int a1, int a2, int a3, int a4, lom_iptr a5)
#else
int Q4511f0::net_send_set_city_data(int a1, int a2, int a3, int a4, int a5)
#endif
{
    if (f4d5c80(a4, (int)a5) != 0) {
        if (a3 == 8) {
#ifdef __LP64__
            lom_iptr x = (a4 & 0xff) == 8 ? a5 : 0;
#else
            int x = (a4 & 0xff) == 8 ? a5 : 0;
#endif
            if (x != 0)
#ifdef __LP64__
            {
                net_send_set_city_name(a1, (const char *)x);
                return 0;
            }
#else
                return f451150(a1, x);
#endif
        }
        return 0;
    }
    M4511f0 m;
    m.packet_init_with_type(0x36);
    m.a = a1;
    m.b = a2;
    m.c = a3;
    m.d = a4;
    m.e = (int)a5;
    return ((Q4511f0 *)&g_584ae8)->f489b70(&m);
}
