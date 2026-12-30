#include "../../include/lom/unit.h"
int __cdecl barter_pack_item(int a, int b, int c, int d)
{
    int x, y;
    if (a == 0)
        return 0;
    if (a >= 1 && a <= 4) {
        x = b;
        y = 0;
    } else {
        x = 0;
        y = c;
    }
    return (((a << 8) | d) << 16) | x | y;
}
