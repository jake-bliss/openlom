#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/res_mgr.h"
extern ResMgr g_584ae8;
struct G11Ts {
    char p[0x10];
    char lom_gap_0[8]; char *recs;
    int n;
    char *tileset_get_type_name(int i);
};
char *G11Ts::tileset_get_type_name(int i)
{
    if (i >= 0 && i < n)
        return recs + 4 + i * 0x58;
    g_584ae8.nop_5047d0("TileSet::GetTypeName - invalid self\r\n");
    return 0;
}
