#include "lom_platform.h"
#include "lom_internal.h"
#include <SDL3/SDL.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef _WIN32
#include <fcntl.h>
#include <regex.h>
#include <unistd.h>
#endif

#ifdef LOM_TEST_HOOKS
static struct {
    bool loaded;
    int n, next;
    uint64_t last;
    struct { uint64_t frame; bool rel; lom_tape_input_ev ev; } *e;
} Scr;

static void script_load(void)
{
    Scr.loaded = true;
    const char *path = SDL_getenv("LOM_T9_SCRIPT");
    FILE *f = path ? fopen(path, "r") : NULL;
    if (!f) return;
    char line[256];
    while (fgets(line, sizeof line, f)) {
        unsigned long long fr;
        unsigned k;
        int a = 0, b = 0, c = 0, d = 0, e = 0;
        bool rel = line[0] == '+';
        if (line[0] == '#' || sscanf(line + rel, "%llu %u %d %d %d %d %d", &fr, &k, &a, &b, &c, &d, &e) < 2) continue;
        void *ne = SDL_realloc(Scr.e, (size_t)(Scr.n + 1) * sizeof *Scr.e);
        if (!ne) break;
        Scr.e = ne;
        Scr.e[Scr.n].frame = fr;
        Scr.e[Scr.n].rel = rel;
        Scr.e[Scr.n].ev = (lom_tape_input_ev){k, a, b, c, d, e};
        Scr.n++;
    }
    fclose(f);
    Scr.last = SDL_GetTicks();
}

void lom_drive_script(void)
{
    if (!Scr.loaded) script_load();
    while (Scr.next < Scr.n) {
        uint64_t now = SDL_GetTicks();
        if (Scr.e[Scr.next].rel ? now - Scr.last < Scr.e[Scr.next].frame : Scr.e[Scr.next].frame > lom_frame_count()) break;
        Scr.last = now;
        lom_pump_emit(Scr.e[Scr.next++].ev);
    }
}
#endif

static struct {
    bool loaded;
    int n, next;
    struct { uint64_t t; int kind, x, y; } *s;
} Clk;

static void clicks_load(void)
{
    Clk.loaded = true;
    const char *v = SDL_getenv("LOM_CLICKS");
    if (!v || !*v) return;
    const char *p = v;
    while (*p) {
        char *end;
        unsigned long ms = strtoul(p, &end, 10);
        if (end == p || *end != ':') break;
        long x = strtol(end + 1, &end, 10);
        if (*end != ',') break;
        long y = strtol(end + 1, &end, 10);
        void *ns = SDL_realloc(Clk.s, (size_t)(Clk.n + 3) * sizeof *Clk.s);
        if (!ns) break;
        Clk.s = ns;
        for (int k = 0; k < 3; k++) {
            Clk.s[Clk.n].t = ms + (uint64_t)k * 150;
            Clk.s[Clk.n].kind = k;
            Clk.s[Clk.n].x = (int)x;
            Clk.s[Clk.n].y = (int)y;
            Clk.n++;
        }
        p = end;
        while (*p == ';' || *p == ' ' || *p == ',') p++;
    }
}

int lom_clicks_fired(void)
{
    return Clk.next > 0;
}

static void clicks_run(int ww, int wh)
{
    if (!Clk.loaded) clicks_load();
    while (Clk.next < Clk.n && SDL_GetTicks() >= Clk.s[Clk.next].t) {
        float px = (float)Clk.s[Clk.next].x, py = (float)Clk.s[Clk.next].y;
        if (lom_window_presents()) lom_logical_to_window(Clk.s[Clk.next].x, Clk.s[Clk.next].y, ww, wh, &px, &py);
        SDL_Event ev;
        SDL_zero(ev);
        if (Clk.s[Clk.next].kind == 0) {
            ev.type = SDL_EVENT_MOUSE_MOTION;
            ev.motion.x = px;
            ev.motion.y = py;
        } else {
            ev.type = Clk.s[Clk.next].kind == 1 ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP;
            ev.button.button = SDL_BUTTON_LEFT;
            ev.button.down = Clk.s[Clk.next].kind == 1;
            ev.button.clicks = 1;
            ev.button.x = px;
            ev.button.y = py;
        }
        SDL_PushEvent(&ev);
        Clk.next++;
    }
}


void lom_native_shot(const char *name) __attribute__((weak));

#define DRV_LOGN 256
static struct {
    bool init, active, quit_sent;
    SDL_Mutex *mu;
    SDL_LogOutputFunction old;
    void *oldud;
    unsigned long seq;
    char ring[DRV_LOGN][200];
    char (*lines)[200];
    int nl, next, cap;
    char xq[16][200];
    int xn;
    uint64_t t0, until;
    bool waitlog;
    unsigned long mark;
    unsigned long scan;
    uint64_t deadline;
    char pat[160];
    int fifo;
    char fbuf[4096];
    int flen;
    FILE *rec;
    uint64_t rect;
    int lastx, lasty;
    bool shift, ctrl, alt;
} D;

static void drv_log(void *ud, int cat, SDL_LogPriority pr, const char *msg)
{
    (void)ud;
    if (D.mu) {
        SDL_LockMutex(D.mu);
        snprintf(D.ring[D.seq % DRV_LOGN], sizeof D.ring[0], "%s", msg);
        D.seq++;
        SDL_UnlockMutex(D.mu);
    }
    if (D.old) D.old(D.oldud, cat, pr, msg);
}

static bool drv_log_match(const char *pat)
{
    bool hit = false;
    SDL_LockMutex(D.mu);
    unsigned long from = D.scan > D.mark ? D.scan : D.mark;
    if (D.seq - from > DRV_LOGN) from = D.seq - DRV_LOGN;
#ifndef _WIN32
    regex_t re;
    if (from < D.seq && regcomp(&re, pat, REG_EXTENDED | REG_NOSUB) == 0) {
        for (unsigned long i = from; i < D.seq && !hit; i++)
            hit = regexec(&re, D.ring[i % DRV_LOGN], 0, NULL, 0) == 0;
        regfree(&re);
    }
#else
    for (unsigned long i = from; i < D.seq && !hit; i++)
        hit = strstr(D.ring[i % DRV_LOGN], pat) != NULL;
#endif
    D.scan = D.seq;
    if (hit) D.mark = D.seq;
    SDL_UnlockMutex(D.mu);
    return hit;
}

static void drv_add_line(const char *l)
{
    if (D.nl == D.cap) {
        int nc = D.cap ? D.cap * 2 : 256;
        void *p = SDL_realloc(D.lines, (size_t)nc * sizeof *D.lines);
        if (!p) return;
        D.lines = p;
        D.cap = nc;
    }
    snprintf(D.lines[D.nl++], sizeof D.lines[0], "%s", l);
}

static void drv_init(void)
{
    D.init = true;
    D.fifo = -1;
    const char *f = SDL_getenv("LOM_DRIVE"), *ff = SDL_getenv("LOM_DRIVE_FIFO"), *rc = SDL_getenv("LOM_DRIVE_RECORD");
    D.t0 = SDL_GetTicks();
    if (rc && *rc) D.rec = fopen(rc, "w");
    if (D.rec) D.rect = D.t0;
    if (f && *f) {
        FILE *fp = fopen(f, "r");
        char line[200];
        while (fp && fgets(line, sizeof line, fp)) {
            line[strcspn(line, "\r\n")] = 0;
            drv_add_line(line);
        }
        if (fp) fclose(fp);
        D.active = true;
    }
#ifndef _WIN32
    if (ff && *ff) {
        D.fifo = open(ff, O_RDONLY | O_NONBLOCK);
        if (D.fifo >= 0) D.active = true;
    }
#endif
    if (D.active) {
        D.mu = SDL_CreateMutex();
        SDL_GetLogOutputFunction(&D.old, &D.oldud);
        SDL_SetLogOutputFunction(drv_log, NULL);
    }
}

static void drv_fifo_read(void)
{
#ifndef _WIN32
    if (D.fifo < 0) return;
    ssize_t n = read(D.fifo, D.fbuf + D.flen, sizeof D.fbuf - 1 - (size_t)D.flen);
    if (n > 0) D.flen += (int)n;
    int s = 0;
    for (int i = 0; i < D.flen; i++) {
        if (D.fbuf[i] == '\n') {
            D.fbuf[i] = 0;
            drv_add_line(D.fbuf + s);
            s = i + 1;
        }
    }
    if (s) {
        memmove(D.fbuf, D.fbuf + s, (size_t)(D.flen - s));
        D.flen -= s;
    }
#endif
}

static void drv_push_mouse(int kind, int x, int y, int btn, int clicks, int ww, int wh)
{
    float px = (float)x, py = (float)y;
    if (lom_window_presents()) lom_logical_to_window(x, y, ww, wh, &px, &py);
    SDL_Event ev;
    SDL_zero(ev);
    if (kind == 0) {
        ev.type = SDL_EVENT_MOUSE_MOTION;
        ev.motion.x = px;
        ev.motion.y = py;
    } else {
        ev.type = kind == 1 ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP;
        ev.button.button = btn;
        ev.button.down = kind == 1;
        ev.button.clicks = (Uint8)clicks;
        ev.button.x = px;
        ev.button.y = py;
    }
    SDL_PushEvent(&ev);
}

static void drv_push_key(const char *name, bool down)
{
    SDL_Scancode sc = SDL_GetScancodeFromName(name);
    if (sc == SDL_SCANCODE_UNKNOWN) {
        SDL_Log("drive: unknown key %s", name);
        return;
    }
    SDL_Event ev;
    SDL_zero(ev);
    ev.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
    ev.key.scancode = sc;
    ev.key.down = down;
    if (sc == SDL_SCANCODE_LSHIFT || sc == SDL_SCANCODE_RSHIFT) D.shift = down;
    if (sc == SDL_SCANCODE_LCTRL || sc == SDL_SCANCODE_RCTRL) D.ctrl = down;
    if (sc == SDL_SCANCODE_LALT || sc == SDL_SCANCODE_RALT) D.alt = down;
    SDL_PushEvent(&ev);
}

static void drv_push_text(const char *name)
{
    static char chars[128][2];
    static bool init;
    if (!init) {
        for (int i = 0; i < 128; i++) chars[i][0] = (char)i;
        init = true;
    }
    SDL_Scancode sc = SDL_GetScancodeFromName(name);
    if (sc == SDL_SCANCODE_UNKNOWN || D.ctrl || D.alt) return;
    int c;
    if (sc >= SDL_SCANCODE_KP_1 && sc <= SDL_SCANCODE_KP_9) c = '1' + (sc - SDL_SCANCODE_KP_1);
    else if (sc == SDL_SCANCODE_KP_0) c = '0';
    else c = (int)SDL_GetKeyFromScancode(sc, D.shift ? SDL_KMOD_SHIFT : SDL_KMOD_NONE, false);
    if (c < 0x20 || c >= 0x7f) return;
    SDL_Event ev;
    SDL_zero(ev);
    ev.type = SDL_EVENT_TEXT_INPUT;
    ev.text.text = chars[c];
    SDL_PushEvent(&ev);
}

static void drv_x(const char *l)
{
    if (D.xn < 16) snprintf(D.xq[D.xn++], sizeof D.xq[0], "%s", l);
}

static void drv_exec(const char *line, int ww, int wh)
{
    char cmd[16] = "", a[160] = "";
    int x = 0, y = 0;
    char b[8] = "l";
    if (sscanf(line, "%15s", cmd) != 1 || cmd[0] == '#') return;
    const char *rest = line + strlen(cmd);
    while (*rest == ' ') rest++;
    snprintf(a, sizeof a, "%s", rest);
    int btn = SDL_BUTTON_LEFT;
    int n = sscanf(rest, "%d %d %7s", &x, &y, b);
    if (n >= 3 && b[0] == 'r') btn = SDL_BUTTON_RIGHT;
    if (!strcmp(cmd, "wait")) {
        D.until = SDL_GetTicks() + (uint64_t)atoi(a);
    } else if (!strcmp(cmd, "move")) {
        drv_push_mouse(0, x, y, 0, 0, ww, wh);
    } else if (!strcmp(cmd, "down") || !strcmp(cmd, "up") || !strcmp(cmd, "down2") || !strcmp(cmd, "up2")) {
        drv_push_mouse(cmd[0] == 'd' ? 1 : 2, x, y, btn, cmd[strlen(cmd) - 1] == '2' ? 2 : 1, ww, wh);
    } else if (!strcmp(cmd, "click") || !strcmp(cmd, "dblclick")) {
        char l[200];
        snprintf(l, sizeof l, "move %d %d", x, y);
        drv_x(l);
        drv_x("wait 120");
        snprintf(l, sizeof l, "down %d %d %s", x, y, b);
        drv_x(l);
        drv_x("wait 100");
        snprintf(l, sizeof l, "up %d %d %s", x, y, b);
        drv_x(l);
        drv_x("wait 100");
        if (cmd[0] == 'd') {
            snprintf(l, sizeof l, "down2 %d %d %s", x, y, b);
            drv_x(l);
            drv_x("wait 100");
            snprintf(l, sizeof l, "up2 %d %d %s", x, y, b);
            drv_x(l);
            drv_x("wait 100");
        }
    } else if (!strcmp(cmd, "key")) {
        char l[200];
        snprintf(l, sizeof l, "keydown %s", a);
        drv_x(l);
        snprintf(l, sizeof l, "keytext %s", a);
        drv_x(l);
        drv_x("wait 80");
        snprintf(l, sizeof l, "keyup %s", a);
        drv_x(l);
        drv_x("wait 80");
    } else if (!strcmp(cmd, "keydown") || !strcmp(cmd, "keyup")) {
        drv_push_key(a, cmd[3] == 'd');
    } else if (!strcmp(cmd, "keytext")) {
        drv_push_text(a);
    } else if (!strcmp(cmd, "text")) {
        lom_pump_text(a);
    } else if (!strcmp(cmd, "shot")) {
        if (lom_native_shot) lom_native_shot(a);
        SDL_Log("drive: shot %s", a);
    } else if (!strcmp(cmd, "waitlog")) {
        char pat[160];
        int ms = 10000;
        char *last = strrchr(a, ' ');
        snprintf(pat, sizeof pat, "%s", a);
        if (last && atoi(last + 1) > 0) {
            ms = atoi(last + 1);
            pat[last - a] = 0;
        }
        snprintf(D.pat, sizeof D.pat, "%s", pat);
        D.scan = 0;
        D.waitlog = true;
        D.deadline = SDL_GetTicks() + (uint64_t)ms;
    } else if (!strcmp(cmd, "close")) {
        SDL_Event ev;
        SDL_zero(ev);
        ev.type = SDL_EVENT_QUIT;
        SDL_Log("drive: close");
        SDL_PushEvent(&ev);
    } else if (!strcmp(cmd, "quit")) {
        SDL_Log("drive: quit");
        lom_request_quit();
        lom_input_close();
    } else {
        SDL_Log("drive: unknown command %s", cmd);
    }
    if (strcmp(cmd, "wait") && strcmp(cmd, "waitlog") && strcmp(cmd, "shot") && strcmp(cmd, "quit")) D.mark = D.mu ? D.seq : 0;
}

static void drv_run(int ww, int wh)
{
    if (!D.init) drv_init();
    if (!D.active) return;
    drv_fifo_read();
    for (int guard = 0; guard < 64; guard++) {
        uint64_t now = SDL_GetTicks();
        if (now < D.until) return;
        if (D.waitlog) {
            if (drv_log_match(D.pat)) {
                SDL_Log("drive: waitlog matched %s", D.pat);
                D.waitlog = false;
            } else if (now >= D.deadline) {
                SDL_Log("drive: waitlog timeout %s", D.pat);
                D.waitlog = false;
            } else
                return;
        }
        char l[200];
        if (D.xn) {
            snprintf(l, sizeof l, "%s", D.xq[0]);
            memmove(D.xq[0], D.xq[1], (size_t)(--D.xn) * sizeof D.xq[0]);
        } else if (D.next < D.nl) {
            snprintf(l, sizeof l, "%s", D.lines[D.next++]);
        } else
            return;
        drv_exec(l, ww, wh);
    }
}

void lom_drive_record(const char *fmt, ...)
{
    if (!D.rec) return;
    uint64_t now = SDL_GetTicks();
    if (now - D.rect >= 5) fprintf(D.rec, "wait %llu\n", (unsigned long long)(now - D.rect));
    D.rect = now;
    va_list ap;
    va_start(ap, fmt);
    vfprintf(D.rec, fmt, ap);
    va_end(ap);
    fputc('\n', D.rec);
    fflush(D.rec);
}

static void text_run(void)
{
    static bool done;
    if (done) return;
    const char *v = SDL_getenv("LOM_TEXT");
    if (!v || !*v) { done = true; return; }
    char *end;
    unsigned long ms = strtoul(v, &end, 10);
    if (end == v || *end != ':') { done = true; return; }
    if (SDL_GetTicks() < ms) return;
    done = true;
    for (const unsigned char *p = (const unsigned char *)end + 1; *p; p++)
        if (*p >= 0x20 && *p < 0x7f) lom_pump_emit((lom_tape_input_ev){LOM_EV_CHAR, *p, 0, 0, 0, 0});
}

void lom_drive_record_move(int x, int y)
{
    if (x != D.lastx || y != D.lasty) lom_drive_record("move %d %d", x, y);
    D.lastx = x;
    D.lasty = y;
}

void lom_drive_run(int ww, int wh)
{
    clicks_run(ww, wh);
    text_run();
    drv_run(ww, wh);
}
