#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/files/zlib_base.h"
#include "../../include/lom/game/files/zlib.h"
#include "../../include/lom/game/files/zlib_inflate.h"

int __cdecl f538fc0(J4InflateBlocks *s, J4ZStreamI *z, int r) __asm__("_inflate_flush_538fc0");
int __cdecl f539100(J4Uint bl, J4Uint bd, J4Huft *tl, J4Huft *td, J4InflateBlocks *s, J4ZStreamI *z);
extern J4Uint g_574770[];
extern char g_574750[], g_574738[];

#define J4_LOAD { p = z->next_in; n = z->avail_in; b = s->bitb; k = s->bitk; q = s->write; m = (J4Uint)(q < s->read ? s->read - q - 1 : s->end - q); }
#define J4_UPDATE { s->bitb = b; s->bitk = k; z->avail_in = n; z->total_in += p - z->next_in; z->next_in = p; s->write = q; }
#define J4_LEAVE { J4_UPDATE return f538fc0(s, z, r); }
#define J4_NEEDBYTE { if (n) r = 0; else J4_LEAVE }
#define J4_NEEDBITS(j) { while (k < (j)) { J4_NEEDBYTE n--; b |= ((J4Ulg)*p++) << k; k += 8; } }
#define J4_DUMPBITS(j) { b >>= (j); k -= (j); }
#define J4_WAVAIL (J4Uint)(q < s->read ? s->read - q - 1 : s->end - q)
#define J4_WRAP { if (q == s->end && s->read != s->window) { q = s->window; m = J4_WAVAIL; } }
#define J4_FLUSH { J4_UPDATE r = f538fc0(s, z, r); J4_LOAD }
#define J4_NEEDOUT { if (m == 0) { J4_WRAP if (m == 0) { J4_FLUSH J4_WRAP if (m == 0) J4_LEAVE } } r = 0; }
#define J4_OUTBYTE(a) { *q++ = (J4Byte)(a); m--; }

extern "C" int __cdecl inflate_codes_5387f0(J4InflateBlocks *s, J4ZStreamI *z, int r)
{LOM_UNSHIFTED("src/eng/5387f0_inflate_codes_5387f0.cpp: layout of J4InflateCodes::$0::$1: not a name clang can look up");
    J4InflateCodes *c = (J4InflateCodes *)s->sub.decode.codes;
    J4Uint j;
    J4Huft *t;
    J4Uint e;
    J4Ulg b;
    J4Uint k;
    J4Byte *p;
    J4Uint n;
    J4Byte *q;
    J4Uint m;
    J4Byte *f;

    J4_LOAD
    while (1) switch (c->mode) {
    case 0:
        if (m >= 258 && n >= 10) {
            J4_UPDATE
            r = f539100(c->lbits, c->dbits, c->ltree, c->dtree, s, z);
            J4_LOAD
            if (r != 0) {
                c->mode = r == 1 ? 7 : 9;
                break;
            }
        }
        c->sub.code.need = c->lbits;
        c->sub.code.tree = c->ltree;
        c->mode = 1;
    case 1:
        j = c->sub.code.need;
        J4_NEEDBITS(j)
        t = c->sub.code.tree + ((J4Uint)b & g_574770[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5719920 + lom_ix(j) * 4) - 5748600) / 4)]);
        J4_DUMPBITS(t->bits)
        e = (J4Uint)t->exop;
        if (e == 0) {
            lom_cst(8, &(c->sub.lit),  (lom_cld(8, &(t->v.base))));
            c->mode = 6;
            break;
        }
        if (e & 16) {
            lom_cst(8, &(c->sub.copy.get),  (e & 15));
            c->len = lom_cld(8, &(t->v.base));
            c->mode = 2;
            break;
        }
        if ((e & 64) == 0) {
            c->sub.code.need = e;
            c->sub.code.tree = t->v.next;
            break;
        }
        if (e & 32) {
            c->mode = 7;
            break;
        }
        c->mode = 9;
        z->msg = g_574750;
        r = -3;
        J4_LEAVE
    case 2:
        j = lom_cld(8, &(c->sub.copy.get));
        J4_NEEDBITS(j)
        c->len += (J4Uint)b & g_574770[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5719920 + lom_ix(j) * 4) - 5748600) / 4)];
        J4_DUMPBITS(j)
        c->sub.code.need = c->dbits;
        c->sub.code.tree = c->dtree;
        c->mode = 3;
    case 3:
        j = c->sub.code.need;
        J4_NEEDBITS(j)
        t = c->sub.code.tree + ((J4Uint)b & g_574770[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5719920 + lom_ix(j) * 4) - 5748600) / 4)]);
        J4_DUMPBITS(t->bits)
        e = (J4Uint)t->exop;
        if (e & 16) {
            lom_cst(8, &(c->sub.copy.get),  (e & 15));
            c->sub.copy.dist = lom_cld(8, &(t->v.base));
            c->mode = 4;
            break;
        }
        if ((e & 64) == 0) {
            c->sub.code.need = e;
            c->sub.code.tree = t->v.next;
            break;
        }
        c->mode = 9;
        z->msg = g_574738;
        r = -3;
        J4_LEAVE
    case 4:
        j = lom_cld(8, &(c->sub.copy.get));
        J4_NEEDBITS(j)
        c->sub.copy.dist += (J4Uint)b & g_574770[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5719920 + lom_ix(j) * 4) - 5748600) / 4)];
        J4_DUMPBITS(j)
        c->mode = 5;
    case 5:
        f = (J4Uint)(q - s->window) >= c->sub.copy.dist ? q - c->sub.copy.dist : s->end - (c->sub.copy.dist - (q - s->window));
        while (c->len) {
            J4_NEEDOUT
            J4_OUTBYTE(*f++)
            if (f == s->end)
                f = s->window;
            c->len--;
        }
        c->mode = 0;
        break;
    case 6:
        J4_NEEDOUT
        J4_OUTBYTE(c->sub.lit)
        c->mode = 0;
        break;
    case 7:
        J4_FLUSH
        if (s->read != s->write)
            J4_LEAVE
        c->mode = 8;
    case 8:
        r = 1;
        J4_LEAVE
    case 9:
        r = -3;
        J4_LEAVE
    default:
        r = -2;
        J4_LEAVE
    }
}
