#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "lom_native.h"
#include "lom_mods.h"
#include "lom_platform.h"

static int on(void)
{
    static int v = -1;
    if (v < 0) v = getenv("LOM_BOOT_TRACE") != NULL;
    return v;
}

static unsigned ms(void)
{
    static uint64_t t0;
    uint64_t t = clock_gettime_nsec_np(CLOCK_UPTIME_RAW) / 1000000u;
    if (!t0) t0 = t;
    return (unsigned)(t - t0);
}

void lom_heap_guard_check_all(const char *when);
/* The message of the script error being reported: it is complete when it arrives here as a milestone. */
extern const char *lom_script_error_text;

void lom_boot_mark(const char *name)
{
    if (name == lom_script_error_text) {
        lom_script_error_text = NULL;
        lom_core_script_error(name);
    }
    lom_heap_guard_check_all(name);
    static char seen[32][48];
    static int n;
    if (!on()) return;
    for (int i = 0; i < n; i++)
        if (!strcmp(seen[i], name)) return;
    if (n < 32) snprintf(seen[n++], sizeof seen[0], "%s", name);
    fprintf(stderr, "milestone %6ums %s\n", ms(), name);
    fflush(stderr);
}

extern char g_584ae8[];
extern int lom_top_dialog(void *) __asm__("__ZN5G10Fd21win_get_top_dialog_idEv");
extern int lom_open_dialog(void *, unsigned) __asm__("__ZN5G10Kp15win_open_dialogEj");
extern int (*lom_mods_key)(void);

static int open_mods(void)
{
    int dialog = lom_mods_key_dialog(lom_top_dialog(g_584ae8));
    return dialog != -1 && lom_open_dialog(g_584ae8, (unsigned)dialog);
}

#ifdef _WIN32
extern int g_gocountdown;
static int g_first_frame, g_in_battle, g_paused;

int lom_err_code;
void *lom_op_fn;

void lom_trail_error(int code, const char *op, const char *msg)
{
    static char last[260];
    static int same, total;
    char text[160], line[260];
    if (op && !strcmp(op, "erroroutput"))
        snprintf(text, sizeof text, "(raised by a script)");
    else
        snprintf(text, sizeof text, "%s", msg ? msg : "");
    if (code == 0x11) {
        char *name = strstr(text, " : ");
        if (name) *name = 0;
    }
    text[strcspn(text, "\r\n")] = 0;
    snprintf(line, sizeof line, "code=%d op=%s: %s", code, op ? op : "-", text);
    same = strcmp(line, last) ? 1 : same + 1;
    if (same > 3 && same % 1000) return;
    memcpy(last, line, sizeof last);
    if (total >= 2000) return;
    total++;
    lom_log(LOM_LOG_WARN, "script error %s (seen %d in a row)", line, same);
}
#endif

/* One line for each step a player's log needs to show where the game stopped. */
void lom_trail(const char *step)
{
#ifdef _WIN32
    lom_log(LOM_LOG_INFO, "trail: %s", step);
    if (!strcmp(step, "battle map ready")) g_first_frame = 1;
#endif
}

#ifdef _WIN32
static void trail_presented(void)
{
    if (g_first_frame) {
        g_first_frame = 0;
        g_in_battle = 1;
        g_paused = -1;
        lom_trail("battle first frame drawn");
    }
    if (g_in_battle && (g_gocountdown > 0) != g_paused) {
        g_paused = g_gocountdown > 0;
        lom_trail(g_paused ? "battle: paused" : "battle: running");
    }
}
#endif

void lom_boot_keys(void)
{
    lom_mods_key = open_mods;
#ifdef _WIN32
    lom_frame_shown = trail_presented;
#endif
}

void lom_boot_frame(void)
{
    static unsigned n;
    n++;
    if (!on()) return;
    if (n == 1) lom_boot_mark("first present");
    if (n == 1 || n % 100 == 0) {
        fprintf(stderr, "milestone %6ums frame %u\n", ms(), n);
        fflush(stderr);
    }
}
