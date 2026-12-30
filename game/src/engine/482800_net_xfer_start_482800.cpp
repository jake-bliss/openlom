#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/direct.h"
extern char g_5cd358[];
struct G5XferN { void f4b9610(char *s) __asm__("__ZN4D4Xf22net_xfer_receive_chunkEl"); };
struct G5Gs11 : GameState { void net_xfer_start_482800(char *s); };
void G5Gs11::net_xfer_start_482800(char *s)
{
    lom_cst ( 8 , & ( *(unsigned *)((char *)this + ( 166408) ) ) , ( GetTickCount() + 1000) ) ;
    ((G5XferN *)&g_5cd358)->f4b9610(s);
}
