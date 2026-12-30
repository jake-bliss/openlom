#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/session.h"
void G2cNet::netsession_dtor()
{
    *(char **)this = g_54d548;
    f4b6870();
}
