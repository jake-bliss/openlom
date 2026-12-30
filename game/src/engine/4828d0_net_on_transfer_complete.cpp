#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/direct.h"
extern char g_5cd358[];
struct G5XferC {
    char *f4b9570(unsigned char a, int b) __asm__("__lom_abi_18f62d0dd8");
    void f4b6f20() __asm__("__ZN4G8Gm21time_turn_step_4b6f20Ev");
};
struct G5CellB { int f4b1e40(int a) __asm__("__lom_abi_9c1f70b38c"); };
struct G5GsC : GameState {
    void net_on_transfer_complete(unsigned char c, int d);
};
void G5GsC::net_on_transfer_complete(unsigned char c, int d)
{
    char *name = ((G5XferC *)&g_5cd358)->f4b9570(c, d);
    switch (c) {
    case 0x44:
    case 0x53:
        break;
    default:
        OutputDebugStringA("unknown transfer\r\n");
        break;
    case 0x47:
        load_game_483120_2(name);
        if (network_session != 0) {
            *(int *)((char *)network_session + (232)) = 1;
            lom_cst ( 8 , & ( *(unsigned *)((char *)this + ( 166408) ) ) , ( GetTickCount()) ) ;
            return;
        }
        break;
    case 0x4d: {
        int r = ((G5CellB *)((char *)this + (2116)))->f4b1e40(1);
        net_post_pkt5d_483ed0();
        if (r == 0) {
            ((G5XferC *)&g_5cd358)->f4b6f20();
            lom_cst ( 8 , & ( *(unsigned *)((char *)this + ( 166408) ) ) , ( GetTickCount()) ) ;
            return;
        }
    }
    }
    lom_cst ( 8 , & ( *(unsigned *)((char *)this + ( 166408) ) ) , ( GetTickCount()) ) ;
}
