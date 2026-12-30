#include "../../include/lom/unit.h"
#include "../../include/lom/types/app_obj.h"
#include "../../include/lom/maps/offmap6810.h"

#include "../../include/lom/maps/offmap16146.h"

#include <string.h>
extern "C" __declspec(dllimport) unsigned __stdcall GetTempFileNameA(const char *, const char *, unsigned, char *);
#include "../../include/lom/direct.h"
extern "C" int __cdecl f53a090(char *buf, const char *fmt, ...);
extern AppObj g_584ae8;
extern char g_5d2358[];
extern char save_temp_lomd_name[];
extern char save_temp_path_cache[];
struct __attribute__((aligned(8))) E4Fn {
    char p0[0x4d488];
    char lom_gap_0[27232]; unsigned tmp[8];
    char dir[260];
    char *save_temp_file_path(int sel, int arg);
};
char *E4Fn::save_temp_file_path(int sel, int arg)
{
    const char *p;
    if (sel < 0 || sel >= 8)
        return "LOM$$$$$.$$$";
    switch (sel) {
    case 5:
        p = "APPLOG.TXT";
        break;
    case 0:
        if (g_584ae8.f6b8 != 0)
            return "multisav/lastsave.lom";
        return "savegame/lastsave.lom";
    case 1:
        p = "LOMGSOUT.TMP";
        break;
    case 2:
        p = "LOMXFERG.TMP";
        break;
    case 3:
        p = "LOMXFERS.TMP";
        break;
    case 4:
        p = "LOMXFERU.TMP";
        break;
    case 6:
        p = "LOM_TSPR.TMP";
        break;
    case 7:
        f53a090(save_temp_lomd_name, "LOMD%.4d.TMP", arg);
        p = save_temp_lomd_name;
        break;
    default:
        tmp[( ( lom_cm ( lom_offmap6810_v , lom_offmap6810_s , 6810 , 316552 + lom_ix ( sel) * 4 ) - 343784 ) / 4 ) ] = GetTempFileNameA(dir, "LOM", tmp[( ( lom_cm ( lom_offmap6810_v , lom_offmap6810_s , 6810 , 316552 + lom_ix ( sel) * 4 ) - 343784 ) / 4 ) ], g_5d2358);
        return g_5d2358;
    }
    strcpy(g_5d2358, dir);
    int n = strlen(g_5d2358);
    if (n > 0) {
        char c = g_5d2358[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6103896 + lom_ix(n - 1)) - 6163892)];
        if (c != '\\' && c != '/')
            strcat(g_5d2358, "\\");
    }
    strcat(g_5d2358, p);
    strcpy(save_temp_path_cache + sel * 0x104, g_5d2358);
    return save_temp_path_cache + sel * 0x104;
}
