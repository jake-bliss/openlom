#include "../../include/lom/unit.h"
extern "C" char *strcpy(char *, const char *);
extern "C" char *strcat(char *, const char *);
#pragma intrinsic(strcpy, strcat)
extern char g_573850[], g_55d4bc[];
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/res_mgr.h"
extern ResMgr g_584ae8;
void __stdcall tileset_report_parse_error(char *name)
{
    char buf[0x12c];
    strcpy(buf, g_573850);
    strcat(buf, name);
    strcat(buf, g_55d4bc);
    g_584ae8.nop_5047d0_2(buf);
}
