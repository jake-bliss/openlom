#include "../../include/lom/unit.h"
int __cdecl f53a090(char *buf, const char *fmt, ...);
void __stdcall net_format_checksum(char *buf, int a, int b)
{
    f53a090(buf, "cksum=%d,%d", a, b);
}
