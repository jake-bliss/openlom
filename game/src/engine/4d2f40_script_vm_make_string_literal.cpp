#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
void G9Sx::script_vm_make_string_literal(G9Val *out, char *s)
{
    struct { int pad; int local_4; } L;
    if (s == 0) {
        lom_cst(8, &(out->t),  (0));
        out->v = L.local_4;
        return;
    }
    char *p = s;
    while (*p != 0) {
        if (*p == '\\') {
            char *q = p;
            char *q1;
            do {
                *q = q[1];
                q1 = q + 1;
                q = q1;
            } while (*q1 != 0);
            switch (*p) {
            case 'r':
                *p = '\r';
                break;
            case 'n':
                *p = '\n';
                break;
            case 't':
                *p = '\t';
                break;
            case '\n':
            case '\r':
                q = p;
                if (*p != 0) {
                    do {
                        *q = q[1];
                        q1 = q + 1;
                        q = q1;
                    } while (*q1 != 0);
                }
                q = p;
                if (*p == '\r' || *p == '\n') {
                    if (*p != 0) {
                        do {
                            *q = q[1];
                            q1 = q + 1;
                            q = q1;
                        } while (*q1 != 0);
                    }
                }
                break;
            case '\\':
                p++;
                break;
            }
        } else {
            p++;
        }
    }
    int len = strlen(s);
    char *n = f4d3110(len + 2);
    if (n == 0) {
        lom_cst(8, &(out->t),  (0));
        out->v = L.local_4;
        return;
    }
    m7c += len + 2;
    strcpy(n, s);
    n[len + 1] = 1;
    lom_cst(8, &(out->t),  (8));
    out->v = (lom_iptr)n;
}
