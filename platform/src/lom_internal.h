#ifndef LOM_INTERNAL_H
#define LOM_INTERNAL_H

#include <stdint.h>

uint32_t lom_core_now(void);
uint32_t lom_core_stamp(void);
void lom_core_frame_done(void);
const char *lom_core_exe_name(void);
void *lom_window_sdl(void);
#include "lom_platform.h"
const lom_gfx_observer *lom_gfx_obs(void);

bool lom_window_presents(void);
void lom_pump_emit(lom_tape_input_ev e);
void lom_pump_text(const char *utf8);
void lom_drive_run(int win_w, int win_h);
void lom_drive_record(const char *fmt, ...);
void lom_drive_record_move(int x, int y);
#ifdef LOM_TEST_HOOKS
void lom_drive_script(void);
#endif

typedef struct {
    uint64_t fed, rendered, callbacks, trimmed, under_frames, max_gap_ns;
    uint32_t trims, underruns, ring, ring_min, ring_max;
} lom_audio_feed_stats;
#ifdef LOM_TEST_HOOKS
void lom_audio_feed_stats_get(lom_audio_feed_stats *o);
void lom_audio_test_hold(int on);
uint32_t lom_audio_test_feed(int16_t *out, uint32_t frames);
#endif

#endif
