#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
extern double const_neg_half_double;
extern int local_player_record_index;
extern Rec1k g_rec_5a7d90[];
struct Ov4a9 { void f517a50(int, int) __asm__("__ZN4S51722map_view_update_vertexEii"); };
extern Ov4a9 g_5876d0;
struct Mp4a9 : Map {
    void core_helper_4a9220(int k, int a1, int a2, int owner);
};
void Mp4a9::core_helper_4a9220(int k, int a1, int a2, int owner)
{
    int rem = k % lw;
    int rb = EF(int, 144);
    int q = k / lw;
    k = rb + a1;
    if (track_vis == 0) return;
    int bit = (1 << owner) & 0xff;
    int v = a2;
    for (int a = -k; a <= k; a++) {
        for (int b = -k; b <= k; b++) {
            int x = rem + a;
            if (x < 0) x += cw;
            else if (x >= cw) x -= cw;
            int y = q + b;
            if (y < 0) y += ch;
            else if (y >= ch) y -= ch;
            int idx = y * cw + x;
            int d = (int)(sqrt((double)(b * b + a * a)) - const_neg_half_double);
            if (d <= a1) {
                locs[idx].flags |= bit;
                v = a2;
            } else if (k > a1) {
                v = (d - a1) * EF(int, 128) / (k - a1);
                if (v > EF(int, 128)) v = ( lom_cld ( 8 , & EF(int, 128 ) ));
                if (v < a2) v = a2;
            }
            if ((locs[idx].flags & bit) != 0 && EF(int, 136) < v) v = ( lom_cld ( 8 , & EF(int, 136 ) ));
            if (owner == g_rec_5a7d90[local_player_record_index].state) {
                short *p = &cells[idx].vis;
                if (*p > v) {
                    *p = (short)v;
                    g_5876d0.f517a50(x, y);
                }
            }
        }
    }
}
