#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
struct D5Pt {
    int lo;
    int hi;
};
int __stdcall lerp_cmp_51b2d0(D5Pt *a, D5Pt *b, D5Pt *c)
{
    int ha = a->hi;
    int hb = b->hi;
    if (hb == ha) {
        if (ha <= c->hi)
            return a->lo <= b->lo;
        return b->lo <= a->lo;
    }
    int hc = c->hi;
    if (ha < hb) {
        if (ha == hc)
            return c->lo <= a->lo;
        if (ha > hc) {
            int d = (hb - hc) >> 16;
            int q = d < 1 ? 0x8000 : (ha - hc) / d;
            return ((b->lo - c->lo) >> 16) * q + c->lo <= a->lo;
        }
        if (hb == hc)
            return c->lo < b->lo;
        if (hb > hc) {
            int d = (hb - ha) >> 16;
            int q = d < 1 ? 0x8000 : (hc - ha) / d;
            return c->lo <= ((b->lo - a->lo) >> 16) * q + a->lo;
        }
        int d = (hc - ha) >> 16;
        int q = d < 1 ? 0x8000 : (hb - ha) / d;
        return ((c->lo - a->lo) >> 16) * q + a->lo <= b->lo;
    }
    if (ha == hc)
        return a->lo <= c->lo;
    if (ha < hc) {
        int d = (hc - hb) >> 16;
        int q = d < 1 ? 0x8000 : (ha - hb) / d;
        return a->lo <= ((c->lo - b->lo) >> 16) * q + b->lo;
    }
    if (hb == hc)
        return b->lo <= c->lo;
    if (hb < hc) {
        int d = (ha - hb) >> 16;
        int q = d < 1 ? 0x8000 : (hc - hb) / d;
        return ((a->lo - b->lo) >> 16) * q + b->lo <= c->lo;
    }
    int d = (ha - hc) >> 16;
    int q = d < 1 ? 0x8000 : (hb - hc) / d;
    return b->lo <= ((a->lo - c->lo) >> 16) * q + c->lo;
}
