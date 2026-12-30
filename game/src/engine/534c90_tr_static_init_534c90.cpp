#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/files/zlib_base.h"
#include "../../include/lom/game/files/zlib.h"

extern "C" void __cdecl gen_codes_534ef0(J4Ct *, int, J4Ush *);
extern "C" unsigned __cdecl bi_reverse_536940(unsigned, int);

extern "C" void __cdecl tr_static_init_534c90(void)
{
    int n;
    int bits;
    int length;
    int code;
    int dist;
    J4Ush bl_count[16];

    if (g_5d4148) return;

    length = 0;
    for (code = 0; code < 28; code++) {
        g_5d3960[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6109536 + lom_ix(code) * 4) - 6169864) / 4)] = length;
        for (n = 0; n < (1 << g_54eac8[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5565128 + lom_ix(code) * 4) - 5566808) / 4)]); n++)
            g_5d3860[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6109280 + lom_ix(length++)) - 6169608)] = (J4Byte)code;
    }
    g_5d3860[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6109280 + lom_ix(length - 1)) - 6169608)] = (J4Byte)code;

    dist = 0;
    for (code = 0; code < 16; code++) {
        g_5d40d0[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6111440 + lom_ix(code) * 4) - 6171768) / 4)] = dist;
        for (n = 0; n < (1 << g_54eb40[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5565248 + lom_ix(code) * 4) - 5566928) / 4)]); n++)
            g_5d39d8[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6109656 + lom_ix(dist++)) - 6169984)] = (J4Byte)code;
    }
    dist >>= 7;
    for (; code < 30; code++) {
        g_5d40d0[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6111440 + lom_ix(code) * 4) - 6171768) / 4)] = dist << 7;
        for (n = 0; n < (1 << (g_54eb40[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5565248 + lom_ix(code) * 4) - 5566928) / 4)] - 7)); n++)
            g_5d39d8[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 6109656 + lom_ix(256 + dist++)) - 6169984)] = (J4Byte)code;
    }

    memset(bl_count, 0, sizeof(bl_count));
    n = 0;
    while (n <= 143) g_5d3bd8[n++].dl = 8, bl_count[8]++;
    while (n <= 255) g_5d3bd8[n++].dl = 9, bl_count[9]++;
    while (n <= 279) g_5d3bd8[n++].dl = 7, bl_count[7]++;
    while (n <= 287) g_5d3bd8[n++].dl = 8, bl_count[8]++;
    gen_codes_534ef0(g_5d3bd8, 287, bl_count);

    for (n = 0; n < 30; n++) {
        g_5d4058[n].dl = 5;
        g_5d4058[n].fc = (J4Ush)bi_reverse_536940(n, 5);
    }
    g_5d4148 = 1;
}
