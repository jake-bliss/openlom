#ifndef LOM_OVERLAY_H
#define LOM_OVERLAY_H

#include "lom_platform.h"

typedef struct {
    int image, x, y, w, h, mirror, rule;
    char name[40];
} lom_overlay_hit;

typedef struct {
    int found, drawn, pack_images;
    unsigned long long scans;
    unsigned long long presents, live, late, hold, carry, bypass, moved, dropped;
    int scan_us, scan_us_max, load_us_max, arrive_us_max;
} lom_overlay_stats;

int lom_overlay_init(const char *pack_path, bool sync);
void lom_overlay_shutdown(void);
bool lom_overlay_active(void);
void lom_overlay_on_frame(void *user, const void *pixels, int pitch, lom_pixfmt fmt);
const void *lom_overlay_present_frame(void *user, const void *pixels, int pitch, int *out_pitch);
void lom_overlay_on_draw(void *user, void *renderer);
int lom_overlay_hits(lom_overlay_hit *out, int max);
void lom_overlay_stats_get(lom_overlay_stats *st);
void lom_overlay_hold(bool on);
void lom_overlay_slow(int ms);
void lom_overlay_max_age(int ms);

#endif
