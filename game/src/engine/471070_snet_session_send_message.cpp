#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/maps/offmap5_2.h"

#include "../../include/lom/lom.h"
#include "j1.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/types/net_player_rec.h"
int J1Sigs2::snet_session_send_message(char *msg, int who)
{
    J1SessEnt *ent;
    if (network_session)
        ent = ((J1Net7890 *)network_session)->net_computer_slot_by_id(who);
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
    int tries = f380;
    int *slot;
    int err;
    unsigned char ctr = (unsigned char)net_send_sequence_by_player[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6102796 + lom_ix(who) * 4) - 6162772) / 4)];
    net_send_sequence_by_player[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6102796 + lom_ix(who) * 4) - 6162772) / 4)] = net_send_sequence_by_player[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6102796 + lom_ix(who) * 4) - 6162772) / 4)] + 1;
    int dest = who - 1;
    (LOM_UNSHIFTED("src/eng/471070_snet_session_send_message.cpp:27: []: object of unknown layout"), msg[5]) = ctr;
    slot = (int *)lom_net_player(this, who);
    do {
        if (f388) {
            unsigned long now = GetTickCount();
            int wait = g_583260 - now + f388;
            if (wait >= f388)
                wait = f388;
            if (wait > 0) {
                ((J1SessBase *)this)->f4b69a0("%s: delaying %d before send %d", 0, wait);
                Sleep(wait);
            }
            g_583260 = now;
        }
        if (f5338b8(dest, msg, *(int *)((LOM_UNSHIFTED("src/eng/471070_snet_session_send_message.cpp:41: +: object of unknown layout"), msg + 0x101))) == 0)
            err = GetLastError();
        else
            err = 0;
        ((J1SessBase *)this)->f4b69a0("%s: sending message to %x", err, *slot);
        if (err >= 0)
            return 1;
        if (cc)
            Sleep(f384);
        ((J1SessBase *)this)->f4b7e20();
    } while (--tries > 0);
    if (cc)
        Sleep(f384);
    ((J1SessBase *)this)->f4b7e20();
    if (ent->z == 0) {
        OutputDebugStringA("Connection Lost\r\n");
        ((J1Net3 *)&g_5cd358)->f4b6f50(who);
        return 0;
    }
    return 1;
}
