#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
int __stdcall net_cb_v11_470450(int a, int b, int c)
{
    if (network_session)
        return network_session->v11((char *)b, (void *)a, (char *)c);
    return 0;
}
