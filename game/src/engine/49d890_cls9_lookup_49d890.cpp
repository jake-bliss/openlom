#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) T49d890 {
    int on;
    char *a(int) __asm__("__ZN4G6Mp18imp_seq_get_recordEi");
    unsigned short *b(int, int, int *) __asm__("__ZN4G6Mp21imp_seq_get_directionEiiPi");
    int cls9_lookup_49d890(int id, int k);
};
int T49d890::cls9_lookup_49d890(int id, int k)
{
    unsigned short *q;
    char *p;
    if (on != 0) {
        p = a(id);
        q = b(id, k, &id);
        if (q != 0 && p != 0) {
            if ((*p & 7) == 4)
                return q[1] * 2 - 1;
            return q[1];
        }
    }
    return 0;
}
