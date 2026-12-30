#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/session.h"
char *G2cNet::netsession_set_host_name(const char *s)
{
    return strncpy((char *)this + (1072), s, 0x80);
}
