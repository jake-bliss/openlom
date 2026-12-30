#include "lom_mods.h"
#include "lom_platform.h"
#include "mods.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <direct.h>
#define change_dir _chdir
#else
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#define change_dir chdir
#endif
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif

enum { ARGS_MAX = 64, ALIVE_SECONDS = 60 };

static struct {
    char folder[LOM_PATH_N], program[LOM_PATH_N], game[LOM_PATH_N];
    char *cwd, *arg[ARGS_MAX + 1];
    int safe, watching, restart, hooked, failed;
    SDL_AtomicInt starting;
    char names[400];
    uint64_t last;
    int alive, seconds;
} B;

static void mark_path(char *out, size_t n, const char *name) { SDL_snprintf(out, n, "%s/%s", B.folder, name); }

static int marked(const char *name, int *value)
{
    char path[LOM_PATH_N + 16];
    size_t len = 0;
    mark_path(path, sizeof path, name);
    char *text = SDL_LoadFile(path, &len);
    if (!text) return 0;
    if (value) *value = atoi(text);
    SDL_free(text);
    return 1;
}

static void mark(const char *name, int value)
{
    char path[LOM_PATH_N + 16], text[16];
    mark_path(path, sizeof path, name);
    int len = SDL_snprintf(text, sizeof text, "%d\n", value);
    if (!SDL_SaveFile(path, text, (size_t)len)) SDL_Log("mods: cannot write %s", path);
}

static void unmark(const char *name)
{
    char path[LOM_PATH_N + 16];
    mark_path(path, sizeof path, name);
    SDL_RemovePath(path);
}

static void ended(void)
{
    unmark("starting");
    unmark("session");
}

/* A start whose menu never came up after a script error stays marked, however the game is closed. */
static void closed_cleanly(void)
{
    if (B.failed && SDL_GetAtomicInt(&B.starting)) unmark("session");
    else ended();
}

#ifdef _WIN32
static void session_over(void)
{
    if (B.watching) closed_cleanly();
}

static void watch_session(void) { lom_on_session_end(session_over); }
#else
static void hung_up(int sig)
{
    (void)sig;
    raise(SIGTERM);
}

/* SDL turns SIGTERM into an ordinary quit but leaves a closed terminal to kill the process. */
static void watch_session(void)
{
    if (signal(SIGHUP, hung_up) == SIG_IGN) signal(SIGHUP, SIG_IGN);
}
#endif

static void find_program(const char *argv0)
{
    B.program[0] = 0;
#if defined(__APPLE__)
    uint32_t n = sizeof B.program;
    if (_NSGetExecutablePath(B.program, &n)) B.program[0] = 0;
#elif defined(__linux__)
    ssize_t n = readlink("/proc/self/exe", B.program, sizeof B.program - 1);
    B.program[n > 0 ? n : 0] = 0;
#endif
    if (!B.program[0] && argv0) SDL_strlcpy(B.program, argv0, sizeof B.program);
}

void lom_mods_boot_args(int *argc, char **argv)
{
    int kept = 1, saved = 0;
    for (int i = 0; i < ARGS_MAX && B.arg[i]; i++) SDL_free(B.arg[i]);
    memset(B.arg, 0, sizeof B.arg);
    SDL_free(B.cwd);
    B.cwd = SDL_GetCurrentDirectory();
    B.safe = B.restart = 0;
    B.game[0] = 0;
    if (*argc < 1) return;
    find_program(argv[0]);
    B.arg[saved++] = SDL_strdup(B.program);
    for (int i = 1; i < *argc; i++) {
        if (!strcmp(argv[i], "--safe")) {
            B.safe = 1;
            continue;
        }
        argv[kept++] = argv[i];
        if (saved < ARGS_MAX && strcmp(argv[i], "--choose") && strncmp(argv[i], "-psn_", 5)) B.arg[saved++] = SDL_strdup(argv[i]);
    }
    argv[kept] = NULL;
    *argc = kept;
}

static void *symbol(const char *library, const char *name)
{
    SDL_SharedObject *so = SDL_LoadObject(library);
    return so ? (void *)SDL_LoadFunction(so, name) : NULL;
}

static int shift_held(void)
{
    const char *given = getenv("LOM_MODS_SHIFT");
    if (given && given[0]) return !strcmp(given, "1");
#if defined(_WIN32)
    short (__stdcall *state)(int) = (short(__stdcall *)(int))symbol("user32.dll", "GetAsyncKeyState");
    return state && (state(0x10) & 0x8000);
#elif defined(__APPLE__)
    uint64_t (*flags)(int32_t) =
        (uint64_t(*)(int32_t))symbol("/System/Library/Frameworks/CoreGraphics.framework/CoreGraphics", "CGEventSourceFlagsState");
    return flags && (flags(0) & 0x20000);
#else
    void *(*display_open)(const char *) = (void *(*)(const char *))symbol("libX11.so.6", "XOpenDisplay");
    unsigned long (*root_of)(void *) = (unsigned long (*)(void *))symbol("libX11.so.6", "XDefaultRootWindow");
    int (*query)(void *, unsigned long, unsigned long *, unsigned long *, int *, int *, int *, int *, unsigned int *) =
        (int (*)(void *, unsigned long, unsigned long *, unsigned long *, int *, int *, int *, int *, unsigned int *))symbol(
            "libX11.so.6", "XQueryPointer");
    int (*display_close)(void *) = (int (*)(void *))symbol("libX11.so.6", "XCloseDisplay");
    if (!display_open || !root_of || !query || !display_close) return 0;
    void *d = display_open(NULL);
    if (!d) return 0;
    unsigned long root, child;
    int rx, ry, x, y;
    unsigned int mask = 0;
    query(d, root_of(d), &root, &child, &rx, &ry, &x, &y, &mask);
    display_close(d);
    return mask & 1;
#endif
}

static int start_without_mods(const char *text)
{
    const char *given = getenv("LOM_MODS_SAFE_ANSWER");
    if (given && given[0]) return strcmp(given, "retry") != 0;
    SDL_Log("mods: %s", text);
    if (lom_mods_unattended()) return 1;
    const SDL_MessageBoxButtonData buttons[] = {
        {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT | SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 1, "Start without mods"},
        {0, 0, "Try again"},
    };
    const SDL_MessageBoxData box = {SDL_MESSAGEBOX_WARNING, NULL, "Lords of Magic", text, 2, buttons, NULL};
    int answer = 1;
    if (!SDL_ShowMessageBox(&box, &answer)) return 1;
    return answer != 0;
}

static void started(void)
{
    if (SDL_CompareAndSwapAtomicInt(&B.starting, 1, 0)) unmark("starting");
}

void lom_mods_hooked(void) { B.hooked = 1; }

static void script_error(const char *text)
{
    if (!SDL_GetAtomicInt(&B.starting) || B.failed) return;
    B.failed = 1;
    SDL_Log("mods: first script error while starting: %s", text);
    char path[LOM_PATH_N + 16], note[sizeof B.names + 8];
    mark_path(path, sizeof path, "starting");
    int len = SDL_snprintf(note, sizeof note, "1\n%s\n", B.names);
    if (!SDL_SaveFile(path, note, (size_t)len)) SDL_Log("mods: cannot write %s", path);
}

void lom_mods_ready(void)
{
    if (SDL_GetAtomicInt(&B.starting)) SDL_Log("mods: the menu was reached");
    started();
}

/* A mod with its own menu never says it is ready: a minute of drawn frames says so instead. */
static void frame_drawn(void)
{
    if (!SDL_GetAtomicInt(&B.starting)) return;
    uint64_t second = SDL_GetTicks() / 1000;
    if (second == B.last) return;
    B.last = second;
    if (++B.alive < B.seconds) return;
    SDL_Log("mods: running for %d seconds without reaching the menu", B.seconds);
    lom_core_on_frame(NULL);
    if (B.failed) return;
    /* With openlom's menu code in place ready is still to come, so a late script error still counts. */
    if (B.hooked) unmark("starting");
    else started();
}

/* An empty LOM_MODS_DIR counts as none; SDL's setter would not reach getenv on Windows. */
static const lom_mod_plan *without_mods(void)
{
    const char *env = getenv("LOM_MODS_DIR");
    char *keep = env ? SDL_strdup(env) : NULL;
    if (keep) setenv("LOM_MODS_DIR", "", 1);
    const lom_mod_plan *plan = lom_mods_init(NULL);
    if (keep) setenv("LOM_MODS_DIR", keep, 1);
    SDL_free(keep);
    return plan;
}

static void failed_menu(char *why, size_t n)
{
    char path[LOM_PATH_N + 16];
    size_t len = 0;
    mark_path(path, sizeof path, "starting");
    char *note = SDL_LoadFile(path, &len);
    char *names = note ? SDL_strchr(note, '\n') : NULL;
    if (names) {
        names++;
        names[SDL_strlen(names) ? SDL_strlen(names) - 1 : 0] = 0;
    }
    SDL_snprintf(why, n, "The main menu did not appear the last time. One of these mods may have a script error: %s.", names ? names : "");
    SDL_free(note);
}

static const lom_mod_plan *guarded(const char *player_mods)
{
    const char *folder = getenv("LOM_MODS_DIR");
    if (!folder || !folder[0]) folder = player_mods;
    SDL_strlcpy(B.folder, folder ? folder : "", sizeof B.folder);
    B.watching = B.hooked = B.failed = 0;
    SDL_SetAtomicInt(&B.starting, 0);
    lom_core_on_script_error(NULL);
    const char *forced = getenv("LOM_MODS_SAFE");
    int on_guard = forced && forced[0] ? !strcmp(forced, "1") : !lom_mods_unattended();
    if (B.safe || (on_guard && shift_held())) {
        SDL_Log("mods: starting without mods, as asked");
        if (B.folder[0]) ended();
        return without_mods();
    }
    const lom_mod_plan *plan = lom_mods_init(player_mods);
    if (!on_guard || !B.folder[0]) return plan;
    if (!plan->on) {
        ended();
        return plan;
    }
    int unclean = 0, failed = 0;
    if (marked("session", &unclean)) unclean++;
    char why[600];
    int unfinished = marked("starting", &failed);
    if (unfinished || unclean >= 2) {
        SDL_strlcpy(why, unfinished ? "The last start with mods did not finish."
                                    : "The game closed unexpectedly the last two times it ran with mods.", sizeof why);
        if (unfinished && failed) failed_menu(why, sizeof why);
        ended();
        if (start_without_mods(why))
            return without_mods();
        unclean = 0;
    }
    SDL_strlcpy(B.names, plan->names, sizeof B.names);
    mark("session", unclean);
    mark("starting", 0);
    B.watching = 1;
    SDL_SetAtomicInt(&B.starting, 1);
    const char *seconds = getenv("LOM_MODS_SAFE_SECONDS");
    B.seconds = seconds && atoi(seconds) > 0 ? atoi(seconds) : ALIVE_SECONDS;
    B.alive = 0;
    B.last = SDL_GetTicks() / 1000;
    lom_core_on_frame(frame_drawn);
    lom_core_on_script_error(script_error);
    watch_session();
    return plan;
}

/* Closed inside a popup's wait, the engine leaves through exit(0) and never gets back to main. */
static void left_by_exit(void)
{
    if (B.watching || B.restart) lom_mods_boot_exit(0);
}

const lom_mod_plan *lom_mods_boot(const char *player_mods)
{
    static int hooked;
    if (!hooked) hooked = !atexit(left_by_exit);
    const lom_mod_plan *plan = guarded(player_mods);
    lom_files_on_openlom(lom_mods_asked);
    if (lom_mods_menu_wanted()) lom_mods_screen_folder(B.folder);
    return plan;
}

/* The list again, once the game folder has been looked at. */
void lom_mods_boot_looked(void)
{
    if (lom_mods_menu_wanted()) lom_mods_screen_folder(B.folder);
}

void lom_mods_restart(void) { B.restart = 1; }

void lom_mods_boot_game(const char *dir) { SDL_strlcpy(B.game, dir ? dir : "", sizeof B.game); }

static void relaunch(void)
{
    char *arg[ARGS_MAX + 3];
    int n = 0;
    for (; n < ARGS_MAX && B.arg[n]; n++) arg[n] = B.arg[n];
    if (B.game[0]) {
        arg[n++] = "--game";
        arg[n++] = B.game;
    }
    arg[n] = NULL;
    int ok = B.arg[0] && B.arg[0][0];
    if (ok && B.cwd) ok = change_dir(B.cwd) == 0;
    if (ok) {
#ifdef _WIN32
        SDL_Process *p = SDL_CreateProcess((const char *const *)arg, false);
        if (p) {
            SDL_DestroyProcess(p);
            return;
        }
#else
        fflush(NULL);
        for (int fd = 3; fd < 1024; fd++) fcntl(fd, F_SETFD, FD_CLOEXEC);
        execv(arg[0], arg);
#endif
    }
    SDL_Log("mods: could not start the game again (%s)", B.arg[0] ? B.arg[0] : "no path");
    if (!lom_mods_unattended())
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Lords of Magic", "Please start the game again.", NULL);
}

void lom_mods_boot_exit(int code)
{
    lom_core_on_frame(NULL);
    lom_core_on_script_error(NULL);
    if (B.watching && code == 0) closed_cleanly();
    SDL_SetAtomicInt(&B.starting, 0);
    B.watching = 0;
    if (!B.restart || code) return;
    B.restart = 0;
    const char *forced = getenv("LOM_MODS_RELAUNCH");
    if (forced && forced[0] ? !strcmp(forced, "1") : !lom_mods_unattended()) relaunch();
}
