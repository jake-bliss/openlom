#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/session.h"
#include "../../include/lom/direct.h"
extern char g_54e640[];
int G2cNet::netsession_select_provider(int n)
{
    if (G2C(G2cDp3 *, 1192) != 0) {
        OutputDebugStringA("SelectProvider called with lpDirectPlay3A already set\r\n");
        return 0;
    }
    if ((LOM_UNSHIFTED("src/eng/44abc0_netsession_select_provider.cpp:10: []: pointer array over a region with no wide slots"), ((const void **)((char *)this + 0x394))[n]) != 0) {
        int rc = ddraw_check_result(f533852((LOM_UNSHIFTED("src/eng/44abc0_netsession_select_provider.cpp:11: []: pointer array over a region with no wide slots"), ((const void **)((char *)this + 0x394))[n]), (char *)this + 0x418, 0),
                         "DirectPlayCreate(provider_guid[provider_number], &lpDirectPlay1, NULL)");
        f4b69a0("%s: DirectPlayCreate", rc, 0);
        if (rc == 0) {
            int hr = G2C(G2cDp1 *, 0x418)->s0(g_54e640, (void **)((char *)this + ( 1192 )));
            f4b69a0("%s: QueryInterface", rc, 0);
            return hr == 0;
        }
    } else {
        OutputDebugStringA("non-dplay modem not currently implemented\r\n");
    }
    return 0;
}
