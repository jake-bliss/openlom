extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/session.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/types/net_player_rec.h"
extern "C" char *strcpy(char *, const char *);
#pragma intrinsic(strcpy, strcmp)
extern char g_5791c8[][0x28];
extern char g_583138[][0x28];
extern int g_5831e0;
#pragma pack(1)
struct G2cCi {
    int dpid;
    int idx;
    char name[0x19];
    int f21;
};
#pragma pack()
void G2cNet::netsession_get_network_computers()
{
    G2cCi ci;
    int sz;
    char msg[0xc8];
    G2C(int, 8) = 0;
    G2C(int, 0x100) = 0;
    if (G2C(G2cDp3 *, 0x4a0) == 0)
        return;
    ddraw_check_result(G2C(G2cDp3 *, 0x4a0)->s12(0, (void *)netsession_enum_players_callback, 0, 0), "lpDirectPlay3A->EnumPlayers(0,EnumPlayersCallback2,(LPVOID)NULL,0)");
    int found = 0;
    int i = 0;
    if (G2C(int, 8) > 0) {
        char *name = g_5791c8[0];
        int *pdpid = (int *)((char *)this + 0x124);
        do {
            int dpid = *pdpid;
            sz = 0x25;
            int rc = ddraw_check_result(G2C(G2cDp3 *, 0x4a0)->s20(dpid, &ci, &sz, 1), "lpDirectPlay3A->GetPlayerData(aPlayerID,&ci,&sz,(DWORD)DPGET_LOCAL)");
            if (sz == 0) {
                ci.dpid = dpid;
                ci.idx = -1;
                for (int j = 0; j < g_5831e0; j++) {
                    if (strcmp(name, g_583138[j]) == 0)
                        ci.idx = j + 1;
                }
                strcpy(ci.name, name);
                ci.f21 = 0;
                if (ci.idx > 0) {
                    sz = 0x25;
                    found = 1;
                    ddraw_check_result(G2C(G2cDp3 *, 0x4a0)->s29(dpid, &ci, 0x25, 1), "lpDirectPlay3A->SetPlayerData(aPlayerID,&ci,sz,(DWORD)DPSET_LOCAL)");
                    OutputDebugStringA("CDPlay::GetNetworkComputers()...Adding player\r\n");
                } else {
                    OutputDebugStringA("CDPlay::GetNetworkComputers()...Error, player name not found!\r\n");
                }
            }
            f4b69a0("%s: GetPlayerData(%d)", rc, i);
            if (rc == 1) {
                if (ci.idx > 0 && ci.idx <= 4 && ci.dpid == dpid && sz == 0x25) {
                    sprintf(msg, "Got info for player %d (dpId=%x)", ci.idx, ci.dpid);
                    f5047d0(msg);
                    *(G2cCi *)lom_net_player(this, ci.idx) = ci;
                    if (ci.dpid == G2C(int, 0x2c4)) {
                        f5047d0("That's me!");
                        G2C(int, 0x120) = ci.idx;
                    }
                    int cur = G2C(int, 0x100);
                    if (cur < ci.idx)
                        cur = ci.idx;
                    G2C(int, 0x100) = cur;
                } else {
                    sprintf(msg, "Error: Invalid player info: id=%d, dpId=%x, sz=%d", ci.idx, ci.dpid, sz);
                    f5047d0(msg);
                }
            }
            i++;
            pdpid++;
            name += 0x28;
        } while (i < G2C(int, 8));
    }
    if (found)
        f4b7f90();
}
