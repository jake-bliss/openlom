#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "lom_platform.h"
#include "lom_mods.h"
#include "../mods/mods_known.h"
#include "lom_native.h"
#include "lom_storm.h"
#include "lom_version.h"
#include "../lom_install.h"
#ifdef _WIN32
void lom_log_system(const char *version);
#endif

extern int lom_winmain(void *hinst, void *hprev, char *cmd, int show) __asm__("__Z14winmain_4ff8b0PvS_Pci");

enum { SW_SHOWDEFAULT = 10, TAPE_FAILED = 97, DATA_FAILED = 96 };

static int env_headless(void)
{
    const char *v = getenv("LOM_T3_HEADLESS");
    if (v && v[0] && v[0] != '0') return 1;
    v = getenv("SDL_VIDEODRIVER");
    return v && !strcasecmp(v, "dummy");
}

static const char *first_env(const char *a, const char *b)
{
    const char *v = getenv(a);
    return v ? v : getenv(b);
}

static char *join_args(int argc, char **argv)
{
    size_t n = 1;
    for (int i = 1; i < argc; i++) n += strlen(argv[i]) + 1;
    char *cmd = calloc(n + 1, 1);
    if (!cmd) return NULL;
    for (int i = 1; i < argc; i++) {
        if (i > 1) strcat(cmd, " ");
        strcat(cmd, argv[i]);
    }
    return cmd;
}

static const lom_mod_plan *known_apply(const char *game, const char *player_mods, const lom_mod_plan *plan)
{
    plan = lom_known_apply(game, player_mods, plan);
    lom_mods_boot_looked();
    char warning[256];
    if (lom_known_warning(warning, sizeof warning)) lom_install_warn(warning);
    char notice[512];
    if (lom_known_notice(notice, sizeof notice)) lom_install_warn(notice);
    return plan;
}

int main(int argc, char **argv)
{
    lom_mods_boot_args(&argc, argv);
    lom_config cfg;
#ifdef _WIN32
    lom_log_system(LOM_VERSION_STRING);
#else
    fprintf(stderr, "openlom %s\n", LOM_VERSION_STRING);
#endif
    memset(&cfg, 0, sizeof cfg);
    cfg.ticks_origin = (uint32_t)(clock_gettime_nsec_np(CLOCK_UPTIME_RAW) / 1000000u);
    const char *slash = argc > 0 && argv[0] ? strrchr(argv[0], '/') : NULL;
#ifdef _WIN32
    const char *back = argc > 0 && argv[0] ? strrchr(argv[0], '\\') : NULL;
    if (back && (!slash || back > slash)) slash = back;
#endif
    cfg.exe_name = argc > 0 && argv[0] ? (slash ? slash + 1 : argv[0]) : NULL;
    const char *rec = first_env("LOM_RECORD", "LOM_T1_RECORD");
    const char *rep = rec ? NULL : first_env("LOM_REPLAY", "LOM_T1_REPLAY");
    cfg.record_path = rec;
    cfg.replay_path = rep;
    int rc = lom_core_init(&cfg);
    if (rc != LOM_OK && (rec || rep)) {
        fprintf(stderr, "lom tape: cannot %s %s (rc %d)\n", rec ? "record to" : "replay", rec ? rec : rep, rc);
        return TAPE_FAILED;
    }
    const char *lvl = getenv("LOM_T1_LOG_LEVEL");
    if (lvl) lom_set_log_level(atoi(lvl));
    lom_window_prefer_headless(env_headless() != 0);
    lom_storm_set_path_resolver(lom_path_resolve);
    lom_storm_set_resolve_only(lom_files_layered);
    lom_install_mods(lom_mods_boot);
    lom_install_looks(lom_known_settle);
    lom_install_known(known_apply);
    lom_install_describe(lom_known_line);
    lom_known_others(lom_install_others);
    lom_crt_on_exit = lom_mods_boot_exit;
    if (!lom_install_boot(&argc, argv)) return DATA_FAILED;
    lom_mods_boot_game(lom_install_game());
    lom_mods_add_game(lom_install_game());
    lom_w32_iat_init();
    lom_boot_mark("main entered, running static initialisers");
    lom_native_run_xcu();
    lom_boot_mark("static initialisers done");
    char *cmd = join_args(argc, argv);
    if (!cmd) return 1;
    lom_boot_keys();
    lom_boot_mark("WinMain entered");
    int code = lom_winmain(NULL, NULL, cmd, SW_SHOWDEFAULT);
    free(cmd);
    lom_core_shutdown();
    lom_mods_boot_exit(code);
    return code;
}
