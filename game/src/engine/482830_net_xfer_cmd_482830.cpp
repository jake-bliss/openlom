#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern char g_5cd358[];
struct G5XferB {
    char *f4b9570(int a, int b) __asm__("__lom_abi_18f62d0dd8");
    int net_send_file_compressed(int a, int b, int c) __asm__("__ZN6J2Xfer24net_send_file_compressedEiii");
};
struct G5GsB : GameState {
    int net_xfer_cmd_482830(int *p);
    void f482af0(char *name) __asm__("__ZN4E2Sv9save_gameEPKc");
};
int G5GsB::net_xfer_cmd_482830(int *p)
{
    G5Pkt m;
    char *name = ((G5XferB *)&g_5cd358)->f4b9570(0x47, -1);
    ((G5PktInit *)&m)->f48cc40();
    f482af0(name);
    if (((G5XferB *)&g_5cd358)->net_send_file_compressed(0x47, *p, -1) == 0) {
        if (network_session != 0)
            network_session->f5047d0("DoXfer failed\r\n");
        return 0;
    }
    int v = *p;
    m.w15 = v;
    m.kind = 0x21;
    m.w19 = v - 1;
    m.w1d = *(int *)((char *)this + (166400));
    return ((G5PktSink *)&g_res)->f489b70(&m);
}
