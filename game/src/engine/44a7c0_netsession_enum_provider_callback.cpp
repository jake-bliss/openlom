#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/session.h"
int __stdcall netsession_enum_provider_callback(const void *guid, const void *name, int a, int b, int c)
{
    if (network_session != 0)
        return network_session->a10(name, guid);
    return 0;
}
