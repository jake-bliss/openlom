#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include <string.h>
extern char g_5d21e8[];
extern char str_colon_backslash[];
extern char str_backslash[];
struct G10Pt {
    char p[0x110];
    char lom_gap_0[48]; char *name;
    char *file_build_cd_path(const char *tail);
};
char *G10Pt::file_build_cd_path(const char *tail)
{
    if (name == 0)
        return 0;
    strcpy(g_5d21e8, name);
    int n = strlen(g_5d21e8);
    if (n == 1)
        strcat(g_5d21e8, str_colon_backslash);
    else {
        char c = g_5d21e8[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6103528 + lom_ix(n - 1)) - 6163524)];
        if (c != '\\' && c != '/')
            strcat(g_5d21e8, str_backslash);
    }
    strcat(g_5d21e8, tail);
    return g_5d21e8;
}
