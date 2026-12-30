#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/files/zlib_base.h"
#include "../../include/lom/game/files/zlib.h"
#include "../../include/lom/game/files/zlib_inflate.h"

int __cdecl f538fc0(J4InflateBlocks *s, J4ZStreamI *z, int r) __asm__("_inflate_flush_538fc0");
int __cdecl f5387f0(J4InflateBlocks *s, J4ZStreamI *z, int r) __asm__("_inflate_codes_5387f0");
int __cdecl f538600(J4Uint *bl, J4Uint *bd, J4Huft **tl, J4Huft **td) __asm__("_inflate_trees_fixed_538600");
J4InflateCodes *__cdecl f5387b0(J4Uint bl, J4Uint bd, J4Huft *tl, J4Huft *td, J4ZStreamI *z) __asm__("_inflate_codes_new_5387b0");
int __cdecl f537fa0(J4Uint *c, J4Uint *bb, void **tb, J4ZStreamI *z) __asm__("_inflate_trees_bits_537fa0");
int __cdecl f538770(void *t, J4ZStreamI *z) __asm__("_inflate_trees_free_538770");
int __cdecl f5384e0(J4Uint nl, J4Uint nd, J4Uint *c, J4Uint *bl, J4Uint *bd, J4Huft **tl, J4Huft **td, J4ZStreamI *z) __asm__("_inflate_trees_dynamic_5384e0");
void __cdecl f538fa0(void *c, J4ZStreamI *z) __asm__("_inflate_codes_free_538fa0");
extern J4Uint g_574770[];
extern J4Uint g_54ec20[];
extern char g_574634[], g_574614[], g_5745f0[], g_5745d4[];

#define J4_LOAD { p = z->next_in; n = z->avail_in; b = s->bitb; k = s->bitk; q = s->write; m = (J4Uint)(q < s->read ? s->read - q - 1 : s->end - q); }
#define J4_UPDATE { s->bitb = b; s->bitk = k; z->avail_in = n; z->total_in += p - z->next_in; z->next_in = p; s->write = q; }
#define J4_LEAVE { J4_UPDATE return f538fc0(s, z, r); }
#define J4_NEEDBYTE { if (n) r = 0; else J4_LEAVE }
#define J4_NEEDBITS(j) { while (k < (j)) { J4_NEEDBYTE n--; b |= ((J4Ulg)*p++) << k; k += 8; } }
#define J4_DUMPBITS(j) { b >>= (j); k -= (j); }
#define J4_WAVAIL (J4Uint)(q < s->read ? s->read - q - 1 : s->end - q)
#define J4_WRAP { if (q == s->end && s->read != s->window) { q = s->window; m = J4_WAVAIL; } }
#define J4_FLUSH { s->write = q; r = f538fc0(s, z, r); q = s->write; m = J4_WAVAIL; }
#define J4_NEEDOUT { if (m == 0) { J4_WRAP if (m == 0) { J4_FLUSH J4_WRAP if (m == 0) J4_LEAVE } } r = 0; }
#define J4_ZFREE(z, p) (*(z)->zfree)((z)->opaque, (p))

extern "C" int __cdecl inflate_blocks_537270(J4InflateBlocks *s, J4ZStreamI *z, int r)
{LOM_UNSHIFTED("src/eng/537270_inflate_blocks_537270.cpp: layout of J4InflateBlocks::$0::$0: not a name clang can look up");
    J4Uint t;
    J4Ulg b;
    J4Uint k;
    J4Byte *p;
    J4Uint n;
    J4Byte *q;
    J4Uint m;

    J4_LOAD
    while (1) switch (s->mode) {
    case 0:
        J4_NEEDBITS(3)
        t = (J4Uint)b & 7;
        s->last = t & 1;
        switch (t >> 1) {
        case 0:
            J4_DUMPBITS(3)
            t = k & 7;
            J4_DUMPBITS(t)
            s->mode = 1;
            break;
        case 1:
            {
                J4Uint bl, bd;
                J4Huft *tl, *td;
                f538600(&bl, &bd, &tl, &td);
                s->sub.decode.codes = f5387b0(bl, bd, tl, td, z);
                if (s->sub.decode.codes == 0) {
                    r = -4;
                    J4_LEAVE
                }
            }
            s->sub.decode.tl = 0;
            s->sub.decode.td = 0;
            J4_DUMPBITS(3)
            s->mode = 6;
            break;
        case 2:
            J4_DUMPBITS(3)
            s->mode = 3;
            break;
        case 3:
            J4_DUMPBITS(3)
            s->mode = 9;
            z->msg = g_574634;
            r = -3;
            J4_LEAVE
        }
        break;
    case 1:
        J4_NEEDBITS(32)
        if ((((~b) >> 16) & 0xffff) != (b & 0xffff)) {
            s->mode = 9;
            z->msg = g_574614;
            r = -3;
            J4_LEAVE
        }
        lom_cst(8, &(s->sub.left),  ((J4Uint)b & 0xffff));
        b = k = 0;
        s->mode = s->sub.left ? 2 : (s->last ? 7 : 0);
        break;
    case 2:
        if (n == 0)
            J4_LEAVE
        J4_NEEDOUT
        t = lom_cld(8, &(s->sub.left));
        if (t > n) t = n;
        if (t > m) t = m;
        memcpy(q, p, t);
        p += t;
        n -= t;
        q += t;
        m -= t;
        if ((s->sub.left -= t) != 0)
            break;
        s->mode = s->last ? 7 : 0;
        break;
    case 3:
        J4_NEEDBITS(14)
        lom_cst(8, &(s->sub.trees.table),  (t = (J4Uint)b & 0x3fff));
        if ((t & 0x1f) > 29 || ((t >> 5) & 0x1f) > 29) {
            s->mode = 9;
            z->msg = g_5745f0;
            r = -3;
            J4_LEAVE
        }
        t = 258 + (t & 0x1f) + ((t >> 5) & 0x1f);
        if ((s->sub.trees.blens = (J4Uint *)(*z->zalloc)(z->opaque, t, 4)) == 0) {
            r = -4;
            J4_LEAVE
        }
        J4_DUMPBITS(14)
        lom_cst(8, &(s->sub.trees.index),  (0));
        s->mode = 4;
    case 4:
        while (s->sub.trees.index < 4 + (s->sub.trees.table >> 10)) {
            J4_NEEDBITS(3)
            s->sub.trees.blens[g_54ec20[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5565472 + lom_ix(s->sub.trees.index++) * 4) - 5567152) / 4)]] = (J4Uint)b & 7;
            J4_DUMPBITS(3)
        }
        while (s->sub.trees.index < 19)
            s->sub.trees.blens[g_54ec20[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5565472 + lom_ix(s->sub.trees.index++) * 4) - 5567152) / 4)]] = 0;
        s->sub.trees.bb = 7;
        t = f537fa0(s->sub.trees.blens, &s->sub.trees.bb, &s->sub.trees.tb, z);
        if (t != 0) {
            J4_ZFREE(z, s->sub.trees.blens);
            if (t == (J4Uint)-3)
                s->mode = 9;
            r = t;
            J4_LEAVE
        }
        lom_cst(8, &(s->sub.trees.index),  (0));
        s->mode = 5;
    case 5:
        while (t = lom_cld(8, &(s->sub.trees.table)), s->sub.trees.index < 258 + (t & 0x1f) + ((t >> 5) & 0x1f)) {
            J4Huft *h;
            J4Uint i, j, c;

            t = s->sub.trees.bb;
            J4_NEEDBITS(t)
            h = (J4Huft *)s->sub.trees.tb + ((J4Uint)b & g_574770[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5719920 + lom_ix(t) * 4) - 5748600) / 4)]);
            t = h->bits;
            c = lom_cld(8, &(h->v.base));
            if (c < 16) {
                J4_DUMPBITS(t)
                s->sub.trees.blens[s->sub.trees.index++] = c;
            } else {
                i = c == 18 ? 7 : c - 14;
                j = c == 18 ? 11 : 3;
                J4_NEEDBITS(t + i)
                J4_DUMPBITS(t)
                j += (J4Uint)b & g_574770[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5719920 + lom_ix(i) * 4) - 5748600) / 4)];
                J4_DUMPBITS(i)
                i = lom_cld(8, &(s->sub.trees.index));
                t = lom_cld(8, &(s->sub.trees.table));
                if (i + j > 258 + (t & 0x1f) + ((t >> 5) & 0x1f) || (c == 16 && i < 1)) {
                    f538770(s->sub.trees.tb, z);
                    J4_ZFREE(z, s->sub.trees.blens);
                    s->mode = 9;
                    z->msg = g_5745d4;
                    r = -3;
                    J4_LEAVE
                }
                c = c == 16 ? s->sub.trees.blens[i - 1] : 0;
                do {
                    s->sub.trees.blens[i++] = c;
                } while (--j);
                lom_cst(8, &(s->sub.trees.index),  (i));
            }
        }
        f538770(s->sub.trees.tb, z);
        s->sub.trees.tb = 0;
        {
            J4Uint bl, bd;
            J4Huft *tl, *td;
            J4InflateCodes *c;

            bl = 9;
            bd = 6;
            t = lom_cld(8, &(s->sub.trees.table));
            t = f5384e0(257 + (t & 0x1f), 1 + ((t >> 5) & 0x1f), s->sub.trees.blens, &bl, &bd, &tl, &td, z);
            J4_ZFREE(z, s->sub.trees.blens);
            if (t != 0) {
                if (t == (J4Uint)-3)
                    s->mode = 9;
                r = t;
                J4_LEAVE
            }
            if ((c = f5387b0(bl, bd, tl, td, z)) == 0) {
                f538770(td, z);
                f538770(tl, z);
                r = -4;
                J4_LEAVE
            }
            s->sub.decode.codes = c;
            s->sub.decode.tl = tl;
            s->sub.decode.td = td;
        }
        s->mode = 6;
    case 6:
        J4_UPDATE
        if ((r = f5387f0(s, z, r)) != 1)
            return f538fc0(s, z, r);
        r = 0;
        f538fa0(s->sub.decode.codes, z);
        f538770(s->sub.decode.td, z);
        f538770(s->sub.decode.tl, z);
        J4_LOAD
        if (!s->last) {
            s->mode = 0;
            break;
        }
        if (k > 7) {
            k -= 8;
            n++;
            p--;
        }
        s->mode = 7;
    case 7:
        s->write = q;
        r = f538fc0(s, z, r);
        q = s->write;
        if (s->read != q)
            J4_LEAVE
        s->mode = 8;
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
