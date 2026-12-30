#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/lom.h"
#ifdef __LP64__
struct L46f7c0Rs {
    const char *f505f50(const char *name) __asm__("__ZN5G11Vh20vm_pop_string_505f50EPj");
    int f5047e0(const char *text, const char *caption, unsigned type) __asm__("__ZN5G10Sn15win_message_boxEPKcS1_j");
};
#endif
#include "j1.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/types/net_player_rec.h"
int J1Sigs2::sigs_session_send_message(unsigned char *p, int n)
{
    J1SessEnt *ent;
    if (network_session)
        ent = ((J1Net7890 *)network_session)->net_computer_slot_by_id(n);
    else
        ent = 0;
    if (f2c4 == 0xffff) {
        OutputDebugStringA("No ThisComputerDPID\r\n");
        return 0;
    }
    if (ent->id == 0xffff) {
        OutputDebugStringA("No dpId\r\n");
        return 0;
    }
    if (ent->z)
        return 1;
    int cnt = f380;
    if (!sigs_session)
        return 0;
    int seq = net_send_sequence_by_player[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6102796 + lom_ix(n) * 4) - 6162772) / 4)];
    net_send_sequence_by_player[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6102796 + lom_ix(n) * 4) - 6162772) / 4)] = seq + 1;
    (LOM_UNSHIFTED("src/eng/46f7c0_sigs_session_send_message.cpp:32: []: object of unknown layout"), p[5]) = (unsigned char)seq;
    int b = n;
    for (;;) {
        if (f388) {
            int t = (int)GetTickCount();
            int w = g_5831e4 - t + f388;
            if (w >= f388)
                w = f388;
            if (w > 0) {
                ((J1SessBase *)this)->f4b69a0("%s: delaying %d before send %d", 0, w);
                Sleep(w);
            }
            g_5831e4 = t;
        }
        if (sigs_session) {
            J1Nd46f7c0 *nd = (J1Nd46f7c0 *)sigs_session;
            if (!nd->net_sigs_connection_status()) {
                ((J1Dbg *)this)->f5047d0("Comm Error: SIGS connection lost");
                ((J1Nd46f7c0 *)sigs_session)->net_sigs_unload();
                J1Nd46f7c0 *o = (J1Nd46f7c0 *)sigs_session;
                if (o) {
                    o->f4eacf0();
                    f53385e(o, str_storm_h_path_lomse, 0x3eb, 0);
                }
                sigs_session = 0;
                ((J1N5cd358 *)&g_5cd358)->f4b6f20();
                if (network_session)
                    ((SNet *)network_session)->v1();
                MessageBoxA(g_584d54, "SIGS connection lost.", "Communications Error", 0);
                return 0;
            }
            b = ((J1Nd46f7c0 *)sigs_session)->f4eb210(n - 1, p, *(int *)((LOM_UNSHIFTED("src/eng/46f7c0_sigs_session_send_message.cpp:63: +: object of unknown layout"), p + 0x101))) ? 1 : -1;
        } else {
            J1Imp54d0c0();
        }
        ((J1SessBase *)this)->f4b69a0("%s: sending message to %x", b, lom_net_player(this, n)->dpid);
        if (b >= 0)
            return 1;
        if (cc)
            Sleep(f384);
        ((J1SessBase *)this)->f4b7e20();
        if (--cnt > 0)
            continue;
        J1Rs46f7c0 *rs = (J1Rs46f7c0 *)&g_584ae8;
#ifdef __LP64__
        const char *title = ((L46f7c0Rs *)rs)->f505f50("gametitle");
        if (((L46f7c0Rs *)rs)->f5047e0(((L46f7c0Rs *)rs)->f505f50("errorsending"), title, 5) == 4) {
#else
        if (rs->f5047e0(rs->f505f50("errorsending", rs->f505f50("gametitle", 5))) == 4) {
#endif
            cnt = f380;
            continue;
        }
        if (cc)
            Sleep(f384);
        ((J1SessBase *)this)->f4b7e20();
        if (ent->z)
            return 1;
        if (!sigs_session)
            return 1;
        OutputDebugStringA("Connection Lost\r\n");
        ((J1N5cd358 *)&g_5cd358)->f4b6f50(n);
        return 0;
    }
}
