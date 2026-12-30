#include "../../include/lom/unit.h"
static const int lom_cn0[] = {0,8,16,24,32,40,48,56,64,72,80,88,96,104,112,120,128,136,144,152,160,168,176,200,208,216,224,232,240,248,256,264,272,280,288,296,304,312,320,328,336,344,352,360,368,384,416,424,432,440,448,456,464,504,536,544,552,560,568,576,584,624,656,664,672,680,688,696,704,744,776,784,792,800,808,816,824,864,896,904,912,920,928,936,944,984,1016,1024,1032,1040,1048,1056,1064,1104,1136,1144,1152,1160,1168,1176,1184,1224,1256,1264,1272,1280,1288,1296,1304,1344,1376,1384,1392,1400,1408,1416,1424,1464,1496,1504,1512,1520,1528,1536,1544,1584,1616,1624,1632,1640,1648,1656,1664,1704,1736,1744,1752,1760,1768,1776,1784,1824,1856,1864,1872,1880,1888,1896,1904,1944,1976,1984,1992,2000,2008,2016,2024,2064,2096,2104,2112,2120,2128,2136,2144,2184,2224,2232,2240,2248,2256,2264,2272,2280,2288,2296,2304,2312,2320,2336,2368};
#include "../../include/lom/game/script/ops_w2b.h"
#include "../../include/lom/game/script/ops_w4c4_b.h"
#define LM_DEC(a, b, c) \
    { \
        ScriptValue t = g->pop(); \
        if (!script_value_decode(&t, a, b, c)) goto err; \
    }
#define LM_DECR(a, b, c) \
    { \
        ScriptValue t = g->pop(); \
        if (!script_value_decode(&t, a, b, c)) { g->raise_error(0xe); return; } \
    }
void __cdecl op_launchmissile(GameScript *vm)
{
    W4c4Ms m;
    int *P, *b, *e, *u;
    float S, scr;
    GameScript *g = vm;
    LM_DEC(&m.f58, (int *)&S, (float *)&P)
    LM_DEC((int *)&P, (int *)&S, (float *)&m.f54)
    LM_DEC((int *)&P, (int *)&S, (float *)&m.f50)
    m.f4c = -1;
    LM_DEC(&m.f48, (int *)&P, &S)
    LM_DEC(&m.f44, (int *)&P, &S)
    LM_DEC(&m.f08, (int *)&P, &S)
    LM_DECR((int *)&P, (int *)&S, (float *)&m.f04)
    LM_DECR(&m.f00, (int *)&P, &S)
    LM_DECR(&m.f30, (int *)&P, &S)
    LM_DECR(&m.f34, (int *)&P, &S)
    if (!g->pop_int(&m.f2c)) return;
    LM_DECR((int *)&P, (int *)&S, &scr)
    *(float *)&m.f28 = scr * g_54dbc0;
    LM_DECR((int *)&P, (int *)&S, (float *)&m.f24)
    LM_DECR(&m.f3c, (int *)&P, &S)
    LM_DECR(&m.f38, (int *)&P, &S)
    LM_DECR(&m.f20, (int *)&P, &S)
    LM_DECR(&m.f40, (int *)&P, &S)
    LM_DECR(&m.f1c, (int *)&P, &S)
    LM_DECR(&m.f18, (int *)&P, &S)
    if (!g->pop_int(&m.f10)) return;
    if (!g->pop_int(&m.f0c)) return;
    b = ((W4c4B4f6000 *)map_entity_table)->f4f6000(m.f0c);
    e = ((W4c4B4f6000 *)map_entity_table)->f4f6000(m.f18);
    u = ((W4c4B485080 *)g_5aa12c)->f485080(m.f0c, 0x2f);
    P = ((W4c4B485080 *)g_5aa12c)->f485080(m.f18, 0x2f);
    if (u && m.f10 >= 0 && m.f10 < u[(38)])
        m.f14 = lom_cld(lom_cnw(lom_cn0, 181, (char *)&(u[(((lom_ix((m.f10 + 3) * 0x13) * 4 - 228) / 76 * 120 + 440) / 4)]) - (char *)(u) + 0), &(u[(((lom_ix((m.f10 + 3) * 0x13) * 4 - 228) / 76 * 120 + 440) / 4)]));
    else
        m.f14 = -1;
    if (b && m.f00 < 0)
        m.f00 = lom_cld(8, &(b[(14)]));
    if (e && m.f08 < 0)
        m.f08 = lom_cld(8, &(e[(14)]));
    if (m.f00 < 0 || m.f00 >= *(int *)(g_5ae958 + (192))) {
        g->set_error_message(g_55cd14);
    } else if (!((W4c4B4b0230 *)g_5ae958)->map_loc_index_valid(m.f08)) {
        g->set_error_message(g_55ccec);
    } else {
        if (!u)
            m.f2c |= 0x10000;
        if (!P)
            m.f2c |= 0x20000;
        if (m.f38 >= 0 && u)
            ((W4c4B41efa0 *)u)->f41efa0(m.f38);
        ((W4c4B4ad860 *)g_5aa12c)->f4ad860(&m);
    }
    return;
err:
    g->throw_error(0xe);
}
