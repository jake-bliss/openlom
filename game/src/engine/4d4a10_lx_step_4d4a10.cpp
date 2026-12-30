#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
int G9Lx::f4d4a10(unsigned *key)
{
    G9Sw t;
    char buf[1000];
    script_lex_next_token(&t, key);
    int *b;
    unsigned a = 0;
    if (err == 0) {
        if (cur < cnt) {
            cur++;
#ifdef __LP64__
            a = lom_cld(8, &(stk[cur - 1].a));
            b = stk[cur - 1].b;
#else
            a = *(unsigned *)((char *)stk + cur * 8 - 8);
            b = *(int **)((char *)stk + cur * 8 - 4);
#endif
        } else {
            err = 6;
            f4d4550();
            b = t.b;
            err = 0;
            aux = 0;
        }
        f4d05e0(a, b);
        f4d2ac0(a, b);
        return 1;
    }
    if (f874 == 0)
        f53a090(buf, "scan failed: line %d column %d\r\n", f878, f87c);
    else
        f53a090(buf, "scan failed: %s: line %d column %d\r\n", LOM_I2P(char *, f874), f878, f87c);
    if (aux == 0)
        f4d4550();
    script_raise_error_message(buf);
    return 0;
}
