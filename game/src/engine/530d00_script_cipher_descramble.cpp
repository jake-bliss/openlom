#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/pools.h"
int G12Z8::script_cipher_descramble(unsigned char *buf, int n)
{
    int i;
    if (*buf < 0x80)
        return 0;
    *buf = *buf + 0x80;
    i = 1;
    lom_cst(8, &(f00),  (0x7b0));
    if (i < n) {
        do {
            int v = f530cc0(0, 0xff);
            buf[i] = buf[i] ^ (unsigned char)v;
            i++;
        } while (i < n);
    }
    return 1;
}
