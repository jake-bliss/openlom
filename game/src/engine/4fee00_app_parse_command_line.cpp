#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
#pragma intrinsic(strlen, strcpy)
extern char str_cmdline_s_switch[], str_cmdline_x_switch[], str_cmdline_debug[], str_cmdline_nodebug[], str_cmdline_cd_switch[], str_cmdline_nompq[], str_cmdline_testseed[], str_cmdline_notrimlogs[], g_5733f8[];
extern int g_5d2ca4;
char *__cdecl f53a560(char *hay, const char *needle);
char *__cdecl f53a220(char *dst, const char *src, unsigned n);
int __cdecl f53b630(char *s);
struct D5Cl {
    char p00[0xc];
    char lom_gap_0[8]; char name[0x104];
    char lom_gap_1[40]; char *dir;
    char p114[0x12c - 0x114];
    char lom_gap_2[8]; int f12c;
    int f130;
    char p134[0x6ac - 0x134];
    char lom_gap_3[188]; int f6ac;
    int f6b0;
    int f6b4;
    void app_parse_command_line(char *args);
};
void D5Cl::app_parse_command_line(char *args)
{
    char *p;
    char *q;
    char sv;
    p = f53a560(args, str_cmdline_s_switch);
    if (p != 0) {
        p += strlen(str_cmdline_s_switch);
        q = p;
        while (' ' < *q)
            q++;
        sv = *q;
        *q = 0;
        f53a220(name, p, 0x103);
        name[(299)] = 0;
        *q = sv;
    }
    p = f53a560(args, str_cmdline_x_switch);
    if (p != 0) {
        p += strlen(str_cmdline_x_switch);
        q = p;
        while (' ' < *q)
            q++;
        sv = *q;
        *q = 0;
        f6ac = f53b630(p);
        *q = sv;
    }
    p = f53a560(args, str_cmdline_testseed);
    if (p != 0) {
        p += strlen(str_cmdline_testseed);
        q = p;
        while (' ' < *q)
            q++;
        sv = *q;
        *q = 0;
        g_5d2ca4 = f53b630(p);
        *q = sv;
    }
    if (f53a560(args, str_cmdline_debug) != 0)
        f6b0 = 1;
    if (f53a560(args, g_5733f8) != 0)
        f6b4 = 0;
    if (f53a560(args, str_cmdline_nodebug) != 0)
        f6b0 = 0;
    if (f53a560(args, str_cmdline_nompq) != 0)
        f12c = 0;
    if (f53a560(args, str_cmdline_notrimlogs) != 0)
        f130 = 0;
    p = f53a560(args, str_cmdline_cd_switch);
    if (p != 0) {
        p += strlen(str_cmdline_cd_switch);
        q = p;
        while (' ' < *q)
            q++;
        sv = *q;
        *q = 0;
        unsigned n = strlen(p);
        if (dir != 0)
            script_dbg_free(dir, script_dbg_file, 0x3f6, 0);
        dir = (char *)script_dbg_alloc(n + 1, script_dbg_file, 0x3fa, 0);
        if (dir != 0)
            strcpy(dir, p);
        *q = sv;
    }
}
