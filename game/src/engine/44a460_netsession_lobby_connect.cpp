#include "../../include/lom/unit.h"
static const int lom_cv0[] = {0,4,160,172,176,1028,1032,1036,1040,1188,1192};
static const int lom_cs0[] = {0,4,8,12,16,20,24,28,32,36,40};
#include "../../include/lom/game/net/session.h"
#include "../../include/lom/direct.h"
extern "C" unsigned strlen(const char *);
#pragma intrinsic(memset, strlen)
extern G2cGuid g_556898;
extern G2cGuid g_5568a8;
extern G2cGuid g_54e810;
extern char g_556af4[];
extern int script_checksum;
extern int exe_checksum;
struct G2cSessDesc {
    int size; int  flags;
    G2cGuid inst; G2cGuid  app;
    int maxPlayers; int  curPlayers;
    const char *name;
    int rest[3];
    int user1; int  user2;
};
struct G2cConn {
    int size; int  flags;
    G2cSessDesc *desc;
    int player;
    G2cGuid sp;
    void *addr;
    int addrSize;
};
int G2cNet::netsession_lobby_connect(char flag)
{
    int size;
    void *dp2;
    G2cGuid dt;
    G2cGuid sp;
    G2cGuid pad;
    G2cLobby *lobby;
    G2C(int, 892) = 0;
    char *cur = g_584ae8.f505f10();
    if (network_session != 0)
        network_session->a11("WON GAME", &g_5568a8, cur);
    if (ddraw_check_result(f533846(0, (char *)this + (1224), 0, 0, 0), "DirectPlayLobbyCreate(NULL, &lpDirectPlayLobbyA, NULL, NULL, 0)") != 1)
        return 0;
    lobby = G2C(G2cLobby *, 1224);
    if (lobby->s8(0, 0, &size) != (int)0x8877001e)
        return 0;
    G2cConn *conn = (G2cConn *)GlobalLock(GlobalAlloc(0x42, size));
    if (G2C(G2cLobby *, 1224)->s8(0, conn, &size) < 0)
        return 0;
    conn->size = 0x28;
    if (flag)
        conn->flags = 2;
    else
        conn->flags = 1;
    memset(&pad, 0, sizeof(pad));
    if (conn->desc == 0)
        conn->desc = (G2cSessDesc *)GlobalLock(GlobalAlloc(0x42, 4));
    memset(conn->desc, 0, (116));
    conn->desc->size = 0x50;
    conn->desc->flags = 0x44;
    conn->desc->maxPlayers = 4;
    conn->desc->name = "THE WON GAME";
    conn->desc->app = g_556898;
    conn->desc->inst = g_5568a8;
    conn->sp = **(G2cGuid **)((char *)this + ( 932 ) + ( lom_cm ( lom_cv0 , lom_cs0 , 11 , 916 + lom_ix ( G2C(int, 1212) * 4)) - 932 ) ) ;
    conn->desc->name = g_556af4;
    conn->desc->user1 = script_checksum;
    conn->desc->user2 = exe_checksum;
    sp = **(G2cGuid **)((char *)this + ( 932 ) + ( lom_cm ( lom_cv0 , lom_cs0 , 11 , 916 + lom_ix ( G2C(int, 1212) * 4)) - 932 ) ) ;
    dt = g_54e810;
    if (flag == 0) {
        conn->addrSize = 0;
        G2cLobby *l = G2C(G2cLobby *, 1224);
        char *host = (char *)this + (1084);
        ddraw_check_result(l->s4(&sp, &dt, host, strlen(host) + 1, 0, &conn->addrSize),
                "lpDirectPlayLobbyA->CreateAddress(SP, DataType, HostAddress, strlen(HostAddress)+1, lpAddress, &lpConnectionSettings->dwAddressSize)");
        void *a = GlobalLock(GlobalAlloc(0x42, conn->addrSize));
        ddraw_check_result(l->s4(&sp, &dt, host, strlen(host) + 1, a, &conn->addrSize),
                "lpDirectPlayLobbyA->CreateAddress(SP, DataType, HostAddress, strlen(HostAddress)+1, lpAddress, &lpConnectionSettings->dwAddressSize)");
        conn->addr = a;
        conn->desc->name = 0;
    }
    lobby = G2C(G2cLobby *, 1224);
    if (ddraw_check_result(lobby->s12(0, 0, conn), "lpDirectPlayLobbyA->SetConnectionSettings(0, 0, lpConnectionSettings)") != 1)
        return 0;
    if (ddraw_check_result(lobby->s3(0, &dp2, 0), "lpDirectPlayLobbyA->Connect(0, &lpDirectPlay2A, NULL)") != 1)
        return 0;
    G2C(void *, 1216) = dp2;
    return 1;
}
