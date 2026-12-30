#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
extern "C" void *memcpy(void *, const void *, unsigned) __asm__("_lom_crt_memcpy");
#pragma intrinsic(memcpy)
#ifdef __LP64__
static __attribute__((noinline)) unsigned char lom_rb(const void *b, unsigned long i) { return *(const unsigned char *)((unsigned long)b + i); }
static __attribute__((noinline)) const unsigned char *lom_rp(const void *b, unsigned long i) { return (const unsigned char *)((unsigned long)b + i); }
#define RB(b, i) lom_rb(b, i)
#define RP(b, i) lom_rp(b, i)
#else
#define RB(b, i) ((b)[i])
#define RP(b, i) ((b) + (i))
#endif
int __cdecl lbm_unpack_body(unsigned char *s, unsigned n, unsigned char *d, unsigned cap)
{
    unsigned o = 0;
    if (n < 4)
        return 0;
    if (s == 0)
        return 0;
    unsigned i = 0;
    unsigned lim = n - 3;
    if (lim != 0) {
        do {
            if (RB(s, i) == 'B' && RB(s, i + 1) == 'O' && RB(s, i + 2) == 'D' && RB(s, i + 3) == 'Y') {
                i += 5;
                break;
            }
            i++;
        } while (i < lim);
    }
    unsigned a = RB(s, i++);
    unsigned b = RB(s, i++);
    unsigned c = RB(s, i++);
    unsigned len = ((a << 8) + b) * 0x100 + c;
    if (RB(s, 0x1e) == 0) {
        if (len > cap)
            return 0;
        memcpy(d, (void *)RP(s, i), len);
        return 1;
    }
    unsigned cnt = 0;
    if (len == 0)
        return 1;
    do {
        if (i >= n)
            return 0;
        unsigned char v = RB(s, i);
        unsigned j = i + 1;
        unsigned no = o;
        unsigned ni = j;
        i = j;
        if (v != 0x80) {
            if (v < 0x81) {
                if (j != n || v != 0) {
                    no = o + 1 + v;
                    if (cap < no)
                        return 0;
                    ni = i + 1 + v;
                    if (n < ni)
                        return 0;
                    memcpy(d + o, RP(s, j), v + 1);
                    cnt = cnt + 1 + v;
                }
            } else {
                if (n <= j)
                    return 0;
                unsigned char f = RB(s, j);
                no = (o - v) + 0x101;
                if (cap < no)
                    return 0;
                if (o < no) {
                    unsigned char *q = d + o;
                    unsigned m = no - o;
                    unsigned k = m >> 2;
                    for (; k != 0; k--) {
                        *(unsigned *)q = (f << 24) | (f << 16) | (f << 8) | f;
                        q += 4;
                    }
                    for (k = m & 3; k != 0; k--)
                        *q++ = f;
                }
                cnt++;
                ni = i + 1;
            }
        }
        cnt++;
        o = no;
        i = ni;
        if (len <= cnt)
            return 1;
    } while (1);
}
