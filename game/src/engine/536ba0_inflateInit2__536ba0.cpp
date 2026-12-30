#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/zlib_base.h"
#include "../../include/lom/game/files/zlib.h"
#include "../../include/lom/game/files/zlib_inflate.h"

extern "C" void *__cdecl zcalloc_534ab0(void *, J4Uint, J4Uint);
extern "C" void __cdecl zcfree_534ad0(void *, void *);
extern "C" J4Ulg __cdecl adler32_534ae0(J4Ulg, const J4Byte *, J4Uint);
extern "C" struct J4InflateBlocks *__cdecl inflate_blocks_new_537200(J4ZStreamI *, J4Ulg (__cdecl *)(J4Ulg, const J4Byte *, J4Uint), J4Uint);
extern "C" int __cdecl inflateEnd_536b50(J4ZStreamI *);
extern "C" int __cdecl inflateReset_536b00(J4ZStreamI *);

extern "C" int __cdecl inflateInit2__536ba0(J4ZStreamI *z, int w, const char *version, int stream_size)
{
    if (version == 0 || version[0] != str_zlib_version[0] || stream_size != sizeof(J4ZStreamI)) {
        return -6;
    }
    if (z == 0) return -2;
    z->msg = 0;
    if (z->zalloc == 0) {
        z->zalloc = zcalloc_534ab0;
        z->opaque = 0;
    }
    if (z->zfree == 0) z->zfree = zcfree_534ad0;
    if ((z->state = (struct J4InflateState *)(*z->zalloc)(z->opaque, 1, sizeof(struct J4InflateState))) == 0)
        return -4;
    z->state->blocks = 0;

    z->state->nowrap = 0;
    if (w < 0) {
        w = -w;
        z->state->nowrap = 1;
    }

    if (w < 8 || w > 15) {
        inflateEnd_536b50(z);
        return -2;
    }
    z->state->wbits = (J4Uint)w;

    if ((z->state->blocks = inflate_blocks_new_537200(z, z->state->nowrap ? 0 : adler32_534ae0, (J4Uint)1 << w)) == 0) {
        inflateEnd_536b50(z);
        return -4;
    }

    inflateReset_536b00(z);
    return 0;
}
