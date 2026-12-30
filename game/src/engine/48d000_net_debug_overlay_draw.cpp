#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/late_classes.h"
#include "../../include/lom/direct.h"
extern "C" char *__cdecl strcat(char *, const char *);
extern "C" unsigned __cdecl strlen(const char *);
#pragma intrinsic(strcat, strlen)
void net_debug_overlay_draw()
{
    if (g_5835ec == 0)
        return;
    if (net_multiplayer_flag == 0 && net_frame_bound != (unsigned)-1 && (int)(net_frame_bound - net_tick) != 0) {
        void *dc = GetDC(g_584d54);
        J2Rc rc;
        rc.left = 0x32;
        rc.top = 0x32;
        rc.right = 0x154;
        rc.bottom = 0x46;
        f53a090(message_format_buffer, g_55c314, net_frame_bound - net_tick);
        DrawTextA(dc, message_format_buffer, strlen(message_format_buffer), &rc, 0);
        ReleaseDC(g_584d54, dc);
    }
    void *dc2 = GetDC(g_584d54);
    int cntA, cntB, ringsave, n;
    cntA = cntB = 0;
    ringsave = ((J2Ring *)&net_packet_queue)->f5262b0();
    n = ((J2Ring *)&net_packet_queue)->ring_queue_count();
    if (n > 0) {
        int k = n;
        do {
            J2Item *it = ((J2Ring *)&net_packet_queue)->f4c4cf0();
            int *r = it->f48c2b0();
            if (r) {
                unsigned v = *r;
                if (v < (unsigned)net_tick && v != (unsigned)-2)
                    cntB++;
                if (it->f48c960() == 0)
                    cntA++;
            }
        } while (--k != 0);
    }
    ((J2Ring *)&net_packet_queue)->ring_queue_set_head(ringsave);
    int t1, t2, t3;
    f5338ac(&t3, &t2, &t1);
    signed char c1 = *((J2Tab *)net_multiplayer_options)->net_option_at(9);
    signed char c2 = ((J2Tab *)net_multiplayer_options)->net_option_at(9)[4];
    unsigned dv = g_583564;
    if (dv <= 1)
        dv = 1;
    unsigned q = (timeGetTime() - g_58355c) / dv;
    char buf1[1000];
    f53a090(buf1, g_55c1d8, g_573428, 0, g_55b578, g_58358c, g_583588, g_583550, q, (int)c2 * (int)c1, g_583574, net_tick, net_frame_bound, g_58356c, g_58357c, g_5835dc, cntA, cntB, 0, g_5aeef4, g_5af150, g_5af154);
    J2Rc rc2;
    rc2.left = 0x96;
    rc2.top = 0x96;
    rc2.right = 0x280;
    rc2.bottom = 0x1e0;
    DrawTextA(dc2, buf1, strlen(buf1), &rc2, 0);
    char b2[100];
    char tmp[100];
    int i, off;
    J2Prec *p;
    b2[0] = 0;
#ifdef __LP64__
    for (i = 0, off = 0, p = (J2Prec *)player_table; off < 0x1d840; i++, off += 0x1d84,
         p = (J2Prec *)((char *)p + LOM_PLSTRIDE)) {
#else
    for (i = 0, off = 0, p = (J2Prec *)player_table; off < 0x1d840; i++, off += 0x1d84, p++) {
#endif
        J2Prec *rec = p;
        if (off < 0 || off >= 0x1d840)
            rec = 0;
        int cur = rec->f15dc;
        if (cur == (network_session ? ((J2Snet *)network_session)->net_local_computer_id() : 1)) {
            f53a090(tmp, g_55c1d4, i);
            strcat(b2, tmp);
        }
    }
    int v[4] = {-1, -1, -1, -1};
    for (int k = 0; k < 4; k++)
        v[k] = ((J2Net3 *)&g_5cd358)->f4b6030(k);
    int w1, w2, w3, w4, w0;
    w1 = current_player;
    w2 = g_5b5ffc;
    w3 = g_5b4278;
    w4 = g_5b24f4;
    w0 = g_5b0770;
    int a1 = network_session ? ((J2Snet *)network_session)->net_local_computer_id() : 1;
    int np;
    if (network_session == 0 || (np = ((J2Snet *)network_session)->nplayers) < 1)
        np = 1;
    f53a090(buf1, g_55c048, script_checksum, np, a1, b2, w0, w4, w3, w2, g_5732fc, g_5732f8, g_5732f4, v[0], v[1], v[2], v[3], w1, t1, t3, t2);
    rc2.left = 0x15e;
    DrawTextA(dc2, buf1, strlen(buf1), &rc2, 0);
    ReleaseDC(g_584d54, dc2);
}
