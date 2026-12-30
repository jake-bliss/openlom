#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8N::net_add_provider_name(const char *s)
{
    strncpy((LOM_UNSHIFTED("src/eng/4b7c20_net_add_provider_name.cpp:4: +: object of unknown layout"), (char *)this + (*(int *)((LOM_UNSHIFTED("src/eng/4b7c20_net_add_provider_name.cpp:4: +: object of unknown layout"), (char *)this + (0x2c8)))) * 0x32 + 0x134), s, 0x30);
    (*(char *)((char *)this + ((*(int *)((LOM_UNSHIFTED("src/eng/4b7c20_net_add_provider_name.cpp:5: +: object of unknown layout"), (char *)this + (0x2c8)))) * 0x32 + 0x164))) = 0;
    (*(int *)((LOM_UNSHIFTED("src/eng/4b7c20_net_add_provider_name.cpp:6: +: object of unknown layout"), (char *)this + (0x2c8)))) = (*(int *)((LOM_UNSHIFTED("src/eng/4b7c20_net_add_provider_name.cpp:6: +: object of unknown layout"), (char *)this + (0x2c8)))) + 1;
    return (*(int *)((LOM_UNSHIFTED("src/eng/4b7c20_net_add_provider_name.cpp:7: +: object of unknown layout"), (char *)this + (0x2c8)))) < 7;
}
