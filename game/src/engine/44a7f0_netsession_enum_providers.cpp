#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/session.h"
int G2cNet::netsession_enum_providers()
{
    (*(int *)((LOM_UNSHIFTED("src/eng/44a7f0_netsession_enum_providers.cpp:4: +: object of unknown layout"), (char *)this + (0x2c8)))) = 0;
    ddraw_check_result(f53384c((void *)netsession_enum_provider_callback, 0), "DirectPlayEnumerate(EnumSP,NULL)");
    return (*(int *)((LOM_UNSHIFTED("src/eng/44a7f0_netsession_enum_providers.cpp:6: +: object of unknown layout"), (char *)this + (0x2c8))));
}
