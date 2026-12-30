#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);
#include "../../include/lom/direct.h"
extern const char net_msg_cleanup_start[], net_msg_cleanup_done[];
extern int g_5cd368;
void G8N::net_interface_cleanup()
{
    OutputDebugStringA(net_msg_cleanup_start);
    G2C(int, 224) = 0;
    G2C(int, 228) = 0;
    G2C(int, 232) = 0;
    g_5cd368 = 0;
    G2C(int, 728) = 0;
    G2C(int, 892) = 0;
    G2C(int, 732) = 0;
    G2C(int, 272) = 1;
    G2C(int, 724) = 0xffff;
    if (G2C(void *, 896) != 0) {
        CloseHandle(G2C(void *, 896));
        lom_cst(8, &((*(int *)((char *)this + (896)))),  (0));
    }
    G2C(int, 932) = 1;
    net_local_computer_id();
    G2C(int, 932) = 1;
    OutputDebugStringA(net_msg_cleanup_done);
}
