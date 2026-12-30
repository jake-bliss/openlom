#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
int __stdcall net_cb_v10_470420(int a, int b, int, int)
{
    if (network_session)
        return network_session->v10((void *)b, (void *)a);
    return 0;
}
