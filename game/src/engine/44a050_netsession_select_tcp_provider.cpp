#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/session.h"
int G2cNet::netsession_select_tcp_provider()
{
    char buf[0x80];
    v18();
    for (int i = 0; i < (*(int *)((LOM_UNSHIFTED("src/eng/44a050_netsession_select_tcp_provider.cpp:6: +: object of unknown layout"), (char *)this + (0x2c8)))); i++) {
        strncpy(buf, (LOM_UNSHIFTED("src/eng/44a050_netsession_select_tcp_provider.cpp:7: +: object of unknown layout"), (char *)this + 0x134) + i * 0x32, 0x80);
        strupr(buf);
        if (strstr(buf, "TCP") != 0) {
            (*(int *)((LOM_UNSHIFTED("src/eng/44a050_netsession_select_tcp_provider.cpp:10: +: object of unknown layout"), (char *)this + (0x49c)))) = i;
            break;
        }
    }
    (*(int *)((LOM_UNSHIFTED("src/eng/44a050_netsession_select_tcp_provider.cpp:14: +: object of unknown layout"), (char *)this + (0xd4)))) = 1;
    (*(int *)((LOM_UNSHIFTED("src/eng/44a050_netsession_select_tcp_provider.cpp:15: +: object of unknown layout"), (char *)this + (0x390)))) = 1;
    (*(int *)((LOM_UNSHIFTED("src/eng/44a050_netsession_select_tcp_provider.cpp:16: +: object of unknown layout"), (char *)this + (0xd0)))) = 1;
    (*(int *)((LOM_UNSHIFTED("src/eng/44a050_netsession_select_tcp_provider.cpp:17: +: object of unknown layout"), (char *)this + (0x36c)))) = 0;
    return (*(int *)((LOM_UNSHIFTED("src/eng/44a050_netsession_select_tcp_provider.cpp:18: +: object of unknown layout"), (char *)this + (0x49c)))) != -1;
}
