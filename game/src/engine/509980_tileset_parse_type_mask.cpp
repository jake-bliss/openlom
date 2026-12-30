#include "../../include/lom/unit.h"
extern "C" char *__cdecl strchr(const char *, int);
int __cdecl f53b630(char *);
unsigned __stdcall tileset_parse_type_mask(char *s)
{
    int neg;
    unsigned mask;
    if (*s == '*')
        return -1;
    if (*s == '~') {
        neg = 1;
        s++;
    } else {
        neg = 0;
    }
    mask = 0;
    while (s != 0 && *s != 0) {
        char *p = strchr(s, '|');
        if (p != 0) {
            *p = 0;
            p++;
        }
        mask |= 1 << f53b630(s);
        s = p;
    }
    if (neg)
        mask = ~mask;
    return mask;
}
