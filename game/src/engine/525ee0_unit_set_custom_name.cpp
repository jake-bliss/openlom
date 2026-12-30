#include "../../include/lom/unit.h"
extern char str_format_s[];
extern "C" int __cdecl sprintf(char *, const char *, ...);
struct __attribute__((aligned(8))) T525ee0 {
    char p[0x28];
    char lom_gap_0[32]; char buf[1];
    int unit_set_custom_name(char *s);
};
int T525ee0::unit_set_custom_name(char *s)
{
    if (s == 0)
        return 0;
    sprintf(buf, str_format_s, s);
    return 1;
}
