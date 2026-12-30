#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/zlib_base.h"
#include "../../include/lom/game/files/zlib.h"
#include "../../include/lom/game/files/zlib_inflate.h"

int __cdecl f537270(J4InflateBlocks *, J4ZStreamI *, int) __asm__("_inflate_blocks_537270");
void __cdecl f537160(J4InflateBlocks *, J4ZStreamI *, J4Ulg *) __asm__("_inflate_blocks_reset_537160");
extern char inflate_msg_unknown_method[], inflate_msg_invalid_window[], inflate_msg_bad_header[], inflate_msg_need_dictionary[], inflate_msg_bad_data_check[];

#define J4_NEEDBYTE {if (z->avail_in == 0) return r; r = J4_F;}
#define J4_F (f == 4 ? -5 : 0)
#define J4_NEXTBYTE (z->avail_in--, z->total_in++, *z->next_in++)

extern "C" int __cdecl inflate_536cd0(J4ZStreamI *z, int f)
{
    int r;
    J4Uint b;

    if (z == 0 || z->state == 0 || z->next_in == 0 || f < 0)
        return -2;
    r = -5;
    while (1) switch (z->state->mode) {
    case 0:
        J4_NEEDBYTE
        if ((( lom_cst ( 8 , & (z->state->sub.method ) , ( J4_NEXTBYTE) ) ) & 0xf) != 8) {
            z->state->mode = 13;
            z->msg = inflate_msg_unknown_method;
            lom_cst(8, &(z->state->sub.marker),  (5));
            break;
        }
        if ((z->state->sub.method >> 4) + 8 > z->state->wbits) {
            z->state->mode = 13;
            z->msg = inflate_msg_invalid_window;
            lom_cst(8, &(z->state->sub.marker),  (5));
            break;
        }
        z->state->mode = 1;
    case 1:
        J4_NEEDBYTE
        b = J4_NEXTBYTE;
        if (((z->state->sub.method << 8) + b) % 31) {
            z->state->mode = 13;
            z->msg = inflate_msg_bad_header;
            lom_cst(8, &(z->state->sub.marker),  (5));
            break;
        }
        if (!(b & 0x20)) {
            z->state->mode = 7;
            break;
        }
        z->state->mode = 2;
    case 2:
        J4_NEEDBYTE
        z->state->sub.check.need = (J4Ulg)J4_NEXTBYTE << 24;
        z->state->mode = 3;
    case 3:
        J4_NEEDBYTE
        z->state->sub.check.need += (J4Ulg)J4_NEXTBYTE << 16;
        z->state->mode = 4;
    case 4:
        J4_NEEDBYTE
        z->state->sub.check.need += (J4Ulg)J4_NEXTBYTE << 8;
        z->state->mode = 5;
    case 5:
        J4_NEEDBYTE
        z->state->sub.check.need += (J4Ulg)J4_NEXTBYTE;
        z->adler = z->state->sub.check.need;
        z->state->mode = 6;
        return 2;
    case 6:
        z->state->mode = 13;
        z->msg = inflate_msg_need_dictionary;
        lom_cst(8, &(z->state->sub.marker),  (0));
        return -2;
    case 7:
        r = f537270(z->state->blocks, z, r);
        if (r == -3) {
            z->state->mode = 13;
            lom_cst(8, &(z->state->sub.marker),  (0));
            break;
        }
        if (r == 0) r = J4_F;
        if (r != 1) return r;
        r = J4_F;
        f537160(z->state->blocks, z, &z->state->sub.check.was);
        if (z->state->nowrap) {
            z->state->mode = 12;
            break;
        }
        z->state->mode = 8;
    case 8:
        J4_NEEDBYTE
        z->state->sub.check.need = (J4Ulg)J4_NEXTBYTE << 24;
        z->state->mode = 9;
    case 9:
        J4_NEEDBYTE
        z->state->sub.check.need += (J4Ulg)J4_NEXTBYTE << 16;
        z->state->mode = 10;
    case 10:
        J4_NEEDBYTE
        z->state->sub.check.need += (J4Ulg)J4_NEXTBYTE << 8;
        z->state->mode = 11;
    case 11:
        J4_NEEDBYTE
        z->state->sub.check.need += (J4Ulg)J4_NEXTBYTE;
        if (z->state->sub.check.was != z->state->sub.check.need) {
            z->state->mode = 13;
            z->msg = inflate_msg_bad_data_check;
            lom_cst(8, &(z->state->sub.marker),  (5));
            break;
        }
        z->state->mode = 12;
    case 12:
        return 1;
    case 13:
        return -3;
    default:
        return -2;
    }
}
