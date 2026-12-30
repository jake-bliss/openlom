extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/graphics/surfaces.h"
#include "../../include/lom/types/net_player_rec.h"
extern int __cdecl f53a090(char *buf, const char *fmt, ...);
extern char g_584458[];
struct D4Rm {
    int f489b50(unsigned k) __asm__("__lom_abi_f051297fea");
};
struct D4Nt {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14(char *p);
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual int v21(char *p);
    virtual void v22();
    virtual int v23(int a);
    void f4b69a0(const char *s, int a, int b) __asm__("__Z9g7_4b69a0iii");
    void f5047d0(const char *msg) __asm__("__ZN4G10N10nop_5047d0Ei");
    int net_local_computer_id() __asm__("__ZN3G8N21net_local_computer_idEv");
    int net_receive_message(char *p);
};
#define D4N(T, o) (*(T *)((char *)this + (o)))
int D4Nt::net_receive_message(char *p)
{LOM_UNSHIFTED("src/eng/471070_snet_session_send_message.cpp: view unknown step: A:__ZN4D4Nt19net_receive_messageEPc:t + 0x-19 as V:__ZN7J1Sigs225snet_session_send_messageEPci:slot~13:385325@src/eng/471070_snet_session_send_message.cpp");
    char buf[0x104];
    p[4] = 0;
    int r = v21(p);
    if (r == 0) {
        int base = *(int *)(p + 0x101);
        int n = ((D4Rm *)&g_584ae8)->f489b50((unsigned char)p[4]) - base - 1;
        if (n >= 0) {
            char *q = p + n;
            n++;
            do {
                *(q + *(int *)(p + 0x101)) = 0;
                q--;
            } while (--n != 0);
        }
        ((D4Rm *)&g_584ae8)->f489b50((unsigned char)p[4]);
        p[8] = p[8] | 1;
        f4b69a0("%s: received message from %x", 0, *(int *)(p + 0x108));
        int me = D4N(int, 724);
        int from = *(int *)(p + 0x108);
        if (from == me) {
            f53a090(buf, "ignored %d", (unsigned char)p[4]);
            f5047d0(buf);
            p[4] = 0;
            return 1;
        }
        if (*(int *)(p + 0x10c) != me) {
            v14(p);
            p[4] = 0;
            return 1;
        }
        if (p[4] == 0x22) {
            int host = D4N(int, 928);
            if (host == net_local_computer_id()) {
                f5047d0("Host ignores COMPUTER_INFO");
                p[4] = 0;
                return 1;
            }
            int *ci = (int *)(p + 0x15);
            f53a090(buf, "Got info for player %d from lpnm (dpId=%x)", ci[1], ci[0]);
            f5047d0(buf);
            if (ci[1] < 1 || ci[1] > 4)
                g_584ae8.f5047d0("Invalid computer_id\r\n");
            struct D4Ci { char b[0x25]; };
            *(D4Ci *)lom_net_player(this, ci[1]) = *(D4Ci *)ci;
            if (*(int *)(p + 0x15) == D4N(int, 724)) {
                f5047d0("It's me");
                D4N(int, 304) = *(int *)(p + 0x19);
            }
            int m = D4N(int, 272);
            if (m < *(int *)(p + 0x19)) m = *(int *)(p + 0x19);
            D4N(int, 272) = m;
            p[4] = 0;
            return 1;
        }
        int idx = v23(*(int *)(p + 0x108));
        char cv = g_584458[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5784664 + lom_ix(idx)) - 5817184)];
        g_584458[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5784664 + lom_ix(idx)) - 5817184)] = cv + 1;
        if ((char)(cv + 1) != p[5]) {
            f53a090(buf, "Error: expected message# %d from %d, got %d", (unsigned char)(cv + 1), idx, (unsigned char)p[5]);
            f5047d0(buf);
            D4N(int, 8) = D4N(int, 8) + 1;
            g_584458[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5784664 + lom_ix(idx)) - 5817184)] = p[5];
            return 1;
        }
    } else {
        p[4] = 0;
        D4N(int, 236) = 0;
        if (r != 1) f4b69a0("%s: receive error", r, 0);
    }
    return 1;
}
