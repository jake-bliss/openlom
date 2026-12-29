#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include <stdint.h>
#include "lom_enhanced.h"
#include "lom_platform.h"
#include "lom_native.h"
#include "../mods/mods_key.h"

extern uint32_t lom_stub_last_error;
const char *lom_core_exe_name(void);

enum {
    NWIN = 16,
    NCLS = 16,
    NTHREAD = 64,
    ATOM0 = 0xc001,
    WIN_BASE = 0x71000000u,
    FAKE_BASE = 0x72000000u,
    MOD_EXE = 0x7e570001u,
    MOD_KERNEL32 = 0x7e570002u,
    MOD_USER32 = 0x7e570007u,
    ACCEL_TOKEN = 0x7e570a01u,
    ERR_INVALID_HANDLE = 6,
    ERR_NOT_ENOUGH_MEMORY = 8,
    ERR_NOT_SUPPORTED = 50,
    ERR_INVALID_PARAMETER = 87,
    ERR_CALL_NOT_IMPLEMENTED = 120,
    ERR_BUFFER_OVERFLOW = 111,
    ERR_MOD_NOT_FOUND = 126,
    ERR_PROC_NOT_FOUND = 127,
    ERR_NO_ASSOCIATION = 1155,
    ERR_INVALID_WINDOW_HANDLE = 1400,
    ERR_CANNOT_FIND_WND_CLASS = 1407,
    ERR_CLASS_ALREADY_EXISTS = 1410,
    STILL_ACTIVE = 259,
    WS_VISIBLE = 0x10000000,
    SW_HIDE = 0,
    SW_MINIMIZE = 6,
    PM_REMOVE = 1,
    RDW_INVALIDATE = 2,
    RDW_VALIDATE = 8,
    RDW_UPDATENOW = 0x100,
    TIME_PERIODIC = 1,
    TIME_EVENT_MASK = 0x30
};

typedef struct {
    uint32_t hwnd, message, wparam, lparam, time;
    int32_t x, y;
} w32_msg;

typedef int32_t (*w32_wndproc)(void *, unsigned, uintptr_t, intptr_t);

typedef struct {
    unsigned style;
    w32_wndproc proc;
    int cb_cls, cb_wnd;
    void *inst, *icon, *cursor, *brush;
    const char *menu, *name;
} w32_wndclass;

typedef struct {
    void *params, *inst, *menu, *parent;
    int cy, cx, y, x;
    int style;
    const char *name, *cls;
    unsigned ex_style;
} w32_createstruct;

typedef struct {
    uint8_t virt;
    uint16_t key, cmd;
} w32_accel;

typedef void (*w32_timecb)(unsigned, unsigned, unsigned long, unsigned long, unsigned long);

struct cls {
    int used;
    char name[64];
    w32_wndproc proc;
};

struct win {
    int used, dying, visible;
    w32_wndproc proc;
    int cls;
};

struct tm_ent {
    struct tm_ent *next;
    lom_timer *t;
    unsigned id;
    w32_timecb cb;
    unsigned long user;
    unsigned flags;
    volatile int dead;
};

struct thr {
    struct thr *next;
    lom_event *ev;
    uint32_t (*fn)(void *);
    void *arg;
    volatile uint32_t code;
    volatile int done;
};

static pthread_mutex_t g_mx = PTHREAD_MUTEX_INITIALIZER;
static struct cls g_cls[NCLS];
static struct win g_win[NWIN + 1];
static void *g_cursor;
static void *g_capwin;
static int g_disp_set;
static int g_mod[3];
static struct tm_ent *g_tm;
static unsigned g_tm_next = 1;
static struct thr *g_thr;
static unsigned g_thr_id;

static void set_err(uint32_t e) { lom_stub_last_error = e; }

static void *tok(uint32_t v) { return (void *)(uintptr_t)v; }

static uint32_t low(const void *h) { return (uint32_t)(uintptr_t)h; }

static int wid(const void *h)
{
    uint32_t v = low(h);
    if (v <= WIN_BASE || v > WIN_BASE + NWIN) return 0;
    int id = (int)(v - WIN_BASE), ok;
    pthread_mutex_lock(&g_mx);
    ok = g_win[id].used;
    pthread_mutex_unlock(&g_mx);
    return ok ? id : 0;
}

static void *hwnd_of(int id) { return id >= 1 && id <= NWIN && g_win[id].used ? tok(WIN_BASE | (unsigned)id) : NULL; }

static void track(const lom_msg *m)
{
    int d = m->message == LOM_WM_KEYDOWN || m->message == LOM_WM_SYSKEYDOWN, u = m->message == LOM_WM_KEYUP || m->message == LOM_WM_SYSKEYUP;
    if ((d || u) && m->wparam >= 0x10 && m->wparam <= 0x12) g_mod[m->wparam - 0x10] = d;
    if (m->message == LOM_WM_KILLFOCUS) g_mod[0] = g_mod[1] = g_mod[2] = 0;
}

static intptr_t disp(const lom_msg *m, void *u)
{
    (void)u;
    int id = (int)m->window;
    if (id < 1 || id > NWIN || !g_win[id].used || !g_win[id].proc) return 0;
    return g_win[id].proc(hwnd_of(id), m->message, m->wparam, m->lparam);
}

static void ensure_disp(void)
{
    if (g_disp_set) return;
    lom_msg_set_dispatcher(disp, NULL);
    g_disp_set = 1;
}

static int env_mode(void)
{
    const char *v = getenv("LOM_WINDOW_MODE");
    if (!v) return LOM_WIN_BORDERLESS;
    if (!strcasecmp(v, "windowed")) return LOM_WIN_WINDOWED;
    if (!strcasecmp(v, "fullscreen")) return LOM_WIN_FULLSCREEN;
    return LOM_WIN_BORDERLESS;
}

static int env_headless(void)
{
    const char *v = getenv("LOM_T3_HEADLESS");
    if (v && v[0] && v[0] != '0') return 1;
    v = getenv("SDL_VIDEODRIVER");
    if (!v) v = getenv("SDL_VIDEO_DRIVER");
    return v && !strcasecmp(v, "dummy");
}

static const w32_accel k_static[] = {
#define A(k, c, f) {(uint8_t)((f) | 1 | 2), (uint16_t)(k), (uint16_t)(c)}
    A(0x30, 1000, 8), A(0x30, 2000, 0x10), A(0x31, 1001, 8), A(0x31, 2001, 0x10),
    A(0x32, 1002, 8), A(0x32, 2002, 0x10), A(0x33, 1003, 8), A(0x33, 2003, 0x10),
    A(0x34, 1004, 8), A(0x34, 2004, 0x10), A(0x35, 1005, 8), A(0x35, 2005, 0x10),
    A(0x36, 1006, 8), A(0x36, 2006, 0x10), A(0x37, 1007, 8), A(0x37, 2007, 0x10),
    A(0x38, 1008, 8), A(0x38, 2008, 0x10), A(0x39, 1009, 8), A(0x39, 2009, 0x10),
    A(0x60, 4000, 0), A(0x61, 4001, 0), A(0x62, 4002, 0), A(0x63, 4003, 0), A(0x64, 4004, 0),
    A(0x65, 4005, 0), A(0x66, 4006, 0), A(0x67, 4007, 0), A(0x68, 4008, 0), A(0x69, 4009, 0),
#undef A
};

void *GetStockObject(int i) { return tok(FAKE_BASE | 0x100u | ((unsigned)i & 0xff)); }

void *LoadCursorA(void *inst, const char *n)
{
    (void)inst;
    return tok(FAKE_BASE | ((uint32_t)(uintptr_t)n & 0xffff));
}

void *LoadIconA(void *inst, const char *n)
{
    (void)inst;
    return tok(FAKE_BASE | 0x10000u | ((uint32_t)(uintptr_t)n & 0xffff));
}

void *LoadAcceleratorsA(void *inst, const char *n)
{
    (void)inst;
    (void)n;
    return tok(ACCEL_TOKEN);
}

int DestroyWindow(void *h);

intptr_t DefWindowProcA(void *h, unsigned m, unsigned w, unsigned l)
{
    (void)l;
    int id = wid(h);
    if (!id) return 0;
    switch (m) {
    case 0x81:
    case 0x84:
    case 0x21:
    case 0x14:
        return 1;
    case 0x0f:
        lom_msg_validate((uint32_t)id);
        return 0;
    case 0x10:
        DestroyWindow(h);
        return 0;
    case 0x112:
        if ((w & 0xfff0) == 0xf060) lom_msg_send((uint32_t)id, LOM_WM_CLOSE, 0, 0);
        return 0;
    case 0x104:
        if (w == 0x73) lom_msg_send((uint32_t)id, 0x112, 0xf060, 0);
        return 0;
    default:
        return 0;
    }
}

unsigned short RegisterClassA(const w32_wndclass *wc)
{
    if (!wc || !wc->proc || !wc->name || (uintptr_t)wc->name < 0x10000) {
        set_err(ERR_INVALID_PARAMETER);
        return 0;
    }
    int slot = -1;
    unsigned short a = 0;
    pthread_mutex_lock(&g_mx);
    for (int i = 0; i < NCLS; i++)
        if (g_cls[i].used && !strcasecmp(g_cls[i].name, wc->name)) {
            slot = -2;
            break;
        }
    if (slot == -1)
        for (int i = 0; i < NCLS; i++)
            if (!g_cls[i].used) {
                slot = i;
                break;
            }
    if (slot >= 0) {
        g_cls[slot].used = 1;
        strncpy(g_cls[slot].name, wc->name, sizeof g_cls[slot].name - 1);
        g_cls[slot].proc = wc->proc;
        a = (unsigned short)(ATOM0 + slot);
    }
    pthread_mutex_unlock(&g_mx);
    if (!a) set_err(slot == -2 ? ERR_CLASS_ALREADY_EXISTS : ERR_NOT_ENOUGH_MEMORY);
    return a;
}

static int find_cls(const char *n)
{
    if (!n) return -1;
    if ((uintptr_t)n < 0x10000) {
        int i = (int)((uintptr_t)n - ATOM0);
        return i >= 0 && i < NCLS && g_cls[i].used ? i : -1;
    }
    for (int i = 0; i < NCLS; i++)
        if (g_cls[i].used && !strcasecmp(g_cls[i].name, n)) return i;
    return -1;
}

void *CreateWindowExA(unsigned ex, const char *cn, const char *title, unsigned style, int x, int y, int w, int h, void *parent, void *menu, void *inst, void *param)
{
    lom_boot_mark("window made");
    int ci = find_cls(cn);
    if (ci < 0 || (low(parent) && !wid(parent))) {
        set_err(ci < 0 ? ERR_CANNOT_FIND_WND_CLASS : ERR_INVALID_WINDOW_HANDLE);
        return NULL;
    }
    ensure_disp();
    int id = 0;
    pthread_mutex_lock(&g_mx);
    for (int i = 1; i <= NWIN; i++)
        if (!g_win[i].used && !g_win[i].dying) {
            id = i;
            g_win[i].dying = 1;
            break;
        }
    pthread_mutex_unlock(&g_mx);
    if (!id) {
        set_err(ERR_NOT_ENOUGH_MEMORY);
        return NULL;
    }
    if (id == LOM_WINDOW_MAIN) {
        lom_window_desc d = {x, y, w, h, env_mode(), env_headless() != 0, title};
#ifdef _WIN32
        lom_log(LOM_LOG_INFO, "game mode %s", lom_mode_get() == LOM_MODE_ENHANCED ? "Enhanced" : "Classic");
#endif
        if (lom_window_open(&d) != LOM_OK) {
            g_win[id].dying = 0;
            set_err(ERR_INVALID_WINDOW_HANDLE);
            return NULL;
        }
    }
    void *hw = tok(WIN_BASE | (unsigned)id);
    g_win[id].proc = g_cls[ci].proc;
    g_win[id].cls = ci;
    g_win[id].visible = 0;
    g_win[id].dying = 0;
    g_win[id].used = 1;
    w32_createstruct cs;
    memset(&cs, 0, sizeof cs);
    cs.params = param;
    cs.inst = inst;
    cs.menu = menu;
    cs.parent = parent;
    cs.cy = h;
    cs.cx = w;
    cs.y = y;
    cs.x = x;
    cs.style = (int)style;
    cs.name = title;
    cs.cls = cn;
    cs.ex_style = ex;
    int32_t nc = g_win[id].proc(hw, 0x81, 0, (intptr_t)&cs);
    int32_t cr = nc ? g_win[id].proc(hw, 0x01, 0, (intptr_t)&cs) : -1;
    if (!nc || cr == -1) {
        g_win[id].used = 0;
        lom_msg_purge_window((uint32_t)id);
        if (id == LOM_WINDOW_MAIN) lom_window_close();
        return NULL;
    }
    if (style & WS_VISIBLE) {
        if (id == LOM_WINDOW_MAIN) lom_window_startup((uint32_t)id);
        else g_win[id].visible = 1;
        lom_msg_invalidate((uint32_t)id);
    }
    return hw;
}

int DestroyWindow(void *h)
{
    int id = wid(h);
    if (!id) {
        set_err(ERR_INVALID_WINDOW_HANDLE);
        return 0;
    }
    if (g_win[id].dying) return 1;
    g_win[id].dying = 1;
    lom_msg_send((uint32_t)id, LOM_WM_DESTROY, 0, 0);
    lom_msg_send((uint32_t)id, 0x82, 0, 0);
    lom_msg_purge_window((uint32_t)id);
    if (low(g_capwin) == low(h)) {
        g_capwin = NULL;
        lom_mouse_capture(false);
    }
    g_win[id].used = 0;
    g_win[id].dying = 0;
    if (id == LOM_WINDOW_MAIN) lom_window_close();
    return 1;
}

static int filter(const void *h, uint32_t *id)
{
    *id = LOM_WINDOW_ANY;
    uint32_t v = low(h);
    if (!v) return 1;
    if (v == 0xffffffffu) {
        *id = LOM_WINDOW_THREAD;
        return 1;
    }
    int w = wid(h);
    if (!w) return 0;
    *id = (uint32_t)w;
    return 1;
}

static void to_msg(w32_msg *o, const lom_msg *m)
{
    memset(o, 0, sizeof *o);
    o->hwnd = m->window ? low(hwnd_of((int)m->window)) : 0;
    o->message = m->message;
    o->wparam = (uint32_t)m->wparam;
    o->lparam = (uint32_t)m->lparam;
    o->time = m->time;
    o->x = m->x;
    o->y = m->y;
}

/* Set by the game: opens the Mods screen if the bare main menu is up. */
int (*lom_mods_key)(void);

static void mods_key(lom_msg *m)
{
    static int held;
    if (lom_mods_take_key(m->message, m->wparam, g_mod[1], g_mod[2], lom_mods_key, &held)) m->message = 0;
}

int PeekMessageA(w32_msg *out, void *h, unsigned lo, unsigned hi, unsigned rm)
{
    uint32_t id;
    if (!filter(h, &id)) {
        set_err(ERR_INVALID_WINDOW_HANDLE);
        return 0;
    }
    ensure_disp();
    lom_native_dd_pace();
    { extern void lom_wd_beat(void); lom_wd_beat(); }
    lom_msg m;
    if (!lom_msg_peek_w(&m, id, lo, hi, (rm & PM_REMOVE) != 0)) {
        if ((rm & PM_REMOVE) && pthread_main_np()) usleep(1000);
        return 0;
    }
    if (rm & PM_REMOVE) {
        track(&m);
        mods_key(&m);
    }
    to_msg(out, &m);
    return 1;
}

int GetMessageA(w32_msg *out, void *h, unsigned lo, unsigned hi)
{
    uint32_t id;
    if (!filter(h, &id)) {
        set_err(ERR_INVALID_WINDOW_HANDLE);
        return -1;
    }
    ensure_disp();
    lom_native_dd_tick();
    lom_msg m;
    int r = lom_msg_get(&m, id, lo, hi) ? 1 : 0;
    track(&m);
    mods_key(&m);
    to_msg(out, &m);
    return r;
}

int TranslateMessage(const w32_msg *m)
{
    lom_msg lm;
    memset(&lm, 0, sizeof lm);
    lm.message = m->message;
    lm.wparam = m->wparam;
    lm.lparam = (int32_t)m->lparam;
    lm.window = (uint32_t)wid(tok(m->hwnd));
    if (m->message == LOM_WM_KEYDOWN && g_mod[1] && !g_mod[2]) {
        unsigned v = m->wparam, c = 0;
        if (v >= 'A' && v <= 'Z') c = v - 'A' + 1;
        else if (v == 0x0d) c = 0x0a;
        else if (v == 0x08) c = 0x7f;
        else if (v >= 0xdb && v <= 0xdd) c = v - 0xc0;
        if (c) return lom_msg_post_to(lm.window, LOM_WM_CHAR, c, lm.lparam) ? 1 : 0;
    }
    return lom_msg_translate(&lm) ? 1 : 0;
}

intptr_t DispatchMessageA(const w32_msg *m)
{
    int id = wid(tok(m->hwnd));
    if (!id) return 0;
    ensure_disp();
    return lom_msg_send((uint32_t)id, m->message, m->wparam, (int32_t)m->lparam);
}

int PostMessageA(void *h, unsigned m, unsigned w, int l)
{
    int id = wid(h);
    if (!id && low(h)) {
        set_err(ERR_INVALID_WINDOW_HANDLE);
        return 0;
    }
    ensure_disp();
    return lom_msg_post_to((uint32_t)id, m, w, l) ? 1 : 0;
}

int SendMessageA(void *h, unsigned m, unsigned w, int l)
{
    int id = wid(h);
    if (!id) {
        set_err(ERR_INVALID_WINDOW_HANDLE);
        return 0;
    }
    ensure_disp();
    return (int)lom_msg_send((uint32_t)id, m, w, l);
}

void PostQuitMessage(int code) { lom_msg_post_quit(code); }

int GetCursorPos(int32_t *p)
{
    int x = 0, y = 0;
    lom_mouse_pos(&x, &y);
    if (!p) return 0;
    p[0] = x;
    p[1] = y;
    return 1;
}

int ShowCursor(int show) { return lom_cursor_display(show != 0); }

int SetCursorPos(int x, int y)
{
    lom_mouse_warp(x, y);
    return 1;
}

void *GetCursor(void) { return g_cursor; }

void *SetCursor(void *c)
{
    void *prev = g_cursor;
    g_cursor = c;
    return prev;
}

int RedrawWindow(void *h, const void *r, void *rg, unsigned fl)
{
    (void)r;
    (void)rg;
    int id = wid(h);
    if (!id) {
        set_err(ERR_INVALID_WINDOW_HANDLE);
        return 0;
    }
    if (fl & RDW_INVALIDATE) lom_msg_invalidate((uint32_t)id);
    if (fl & RDW_VALIDATE) lom_msg_validate((uint32_t)id);
    if ((fl & RDW_UPDATENOW) && lom_msg_paint_pending((uint32_t)id)) lom_msg_send((uint32_t)id, LOM_WM_PAINT, 0, 0);
    return 1;
}

int UpdateWindow(void *h)
{
    int id = wid(h);
    if (!id) {
        set_err(ERR_INVALID_WINDOW_HANDLE);
        return 0;
    }
    if (lom_msg_paint_pending((uint32_t)id)) lom_msg_send((uint32_t)id, LOM_WM_PAINT, 0, 0);
    return 1;
}

int ValidateRect(void *h, const void *r)
{
    (void)r;
    int id = wid(h);
    if (!id) {
        set_err(ERR_INVALID_WINDOW_HANDLE);
        return 0;
    }
    lom_msg_validate((uint32_t)id);
    return 1;
}

int ShowWindow(void *h, int cmd)
{
    int id = wid(h), was;
    if (!id) {
        set_err(ERR_INVALID_WINDOW_HANDLE);
        return 0;
    }
    if (id == LOM_WINDOW_MAIN) was = lom_window_show(cmd) == 1;
    else {
        was = g_win[id].visible;
        g_win[id].visible = cmd != SW_HIDE;
    }
    if (cmd != SW_HIDE && cmd != SW_MINIMIZE) lom_msg_invalidate((uint32_t)id);
    return was;
}

int IsWindow(void *h) { return wid(h) != 0; }

int IsWindowVisible(void *h)
{
    int id = wid(h);
    if (!id) return 0;
    return id == LOM_WINDOW_MAIN ? lom_window_visible() : g_win[id].visible;
}

int IsIconic(void *h)
{
    int id = wid(h);
    return id == LOM_WINDOW_MAIN && lom_window_iconic();
}

void *SetCapture(void *h)
{
    void *prev = g_capwin;
    if (!wid(h)) {
        set_err(ERR_INVALID_WINDOW_HANDLE);
        return NULL;
    }
    g_capwin = h;
    lom_mouse_capture(true);
    return prev;
}

int ReleaseCapture(void)
{
    g_capwin = NULL;
    lom_mouse_capture(false);
    return 1;
}

short GetAsyncKeyState(int vk)
{
    if (vk >= 0xa0 && vk <= 0xa1) vk = LOM_VK_SHIFT;
    else if (vk >= 0xa2 && vk <= 0xa3) vk = LOM_VK_CONTROL;
    else if (vk >= 0xa4 && vk <= 0xa5) vk = LOM_VK_MENU;
    return lom_key_state(vk) ? (short)0x8000 : 0;
}

int IsDialogMessageA(void *h, const w32_msg *m)
{
    (void)h;
    (void)m;
    return 0;
}

int TranslateAcceleratorA(void *h, void *ha, const w32_msg *m)
{
    (void)ha;
    int id = wid(h);
    if (!id) return 0;
    int vk = (int)(m->wparam & 0xff);
    if (m->message != LOM_WM_KEYDOWN && m->message != LOM_WM_SYSKEYDOWN) return 0;
    int sh = g_mod[0], ct = g_mod[1], al = g_mod[2];
    for (size_t i = 0; i < sizeof k_static / sizeof k_static[0]; i++) {
        const w32_accel *a = &k_static[i];
        if (a->key != vk) continue;
        if (!!(a->virt & 4) != sh || !!(a->virt & 8) != ct || !!(a->virt & 0x10) != al) continue;
        if (vk >= 0x60 && vk <= 0x69) lom_input_drop_char((unsigned)('0' + vk - 0x60));
        lom_msg_send((uint32_t)id, LOM_WM_COMMAND, (uintptr_t)(a->cmd | (1u << 16)), 0);
        return 1;
    }
    return 0;
}

static const uint8_t k_syspal_lo[10][3] = {
    {0x00, 0x00, 0x00}, {0x80, 0x00, 0x00}, {0x00, 0x80, 0x00}, {0x80, 0x80, 0x00}, {0x00, 0x00, 0x80},
    {0x80, 0x00, 0x80}, {0x00, 0x80, 0x80}, {0xc0, 0xc0, 0xc0}, {0xc0, 0xdc, 0xc0}, {0xa6, 0xca, 0xf0}};
static const uint8_t k_syspal_hi[10][3] = {
    {0xff, 0xfb, 0xf0}, {0xa0, 0xa0, 0xa4}, {0x80, 0x80, 0x80}, {0xff, 0x00, 0x00}, {0x00, 0xff, 0x00},
    {0xff, 0xff, 0x00}, {0x00, 0x00, 0xff}, {0xff, 0x00, 0xff}, {0x00, 0xff, 0xff}, {0xff, 0xff, 0xff}};

unsigned GetSystemPaletteEntries(void *dc, unsigned start, unsigned n, uint8_t *out)
{
    (void)dc;
    if (!out) return 256;
    if (start >= 256) return 0;
    if (n > 256 - start) n = 256 - start;
    for (unsigned i = 0; i < n; i++) {
        unsigned k = start + i;
        const uint8_t *c = k < 10 ? k_syspal_lo[k] : k >= 246 ? k_syspal_hi[k - 246] : NULL;
        out[i * 4] = c ? c[0] : 0;
        out[i * 4 + 1] = c ? c[1] : 0;
        out[i * 4 + 2] = c ? c[2] : 0;
        out[i * 4 + 3] = 0;
    }
    return n;
}

int GetSystemMetrics(int n)
{
    int w = 0, h = 0;
    if (n != 0 && n != 1) return 0;
    if (lom_display_size(&w, &h) != LOM_OK) {
        w = LOM_SCREEN_W;
        h = LOM_SCREEN_H;
    }
    return n == 0 ? w : h;
}

void *GetForegroundWindow(void) { return lom_window_active() ? hwnd_of(LOM_WINDOW_MAIN) : NULL; }

void *GetFocus(void) { return lom_window_active() ? hwnd_of(LOM_WINDOW_MAIN) : NULL; }

int SetForegroundWindow(void *h)
{
    int id = wid(h);
    if (!id) {
        set_err(ERR_INVALID_WINDOW_HANDLE);
        return 0;
    }
    if (id == LOM_WINDOW_MAIN) lom_window_activate();
    return 1;
}

void *SetActiveWindow(void *h)
{
    int id = wid(h);
    void *prev = GetFocus();
    if (!id) {
        set_err(ERR_INVALID_WINDOW_HANDLE);
        return NULL;
    }
    if (id == LOM_WINDOW_MAIN) lom_window_activate();
    return prev;
}

void *SetFocus(void *h) { return SetActiveWindow(h); }

struct gdi_glyph {
    char ch;
    uint8_t advance;
    uint16_t rows[10];
};

static const struct gdi_glyph k_system_glyphs[] = {
    {'0', 7, {0x01e, 0x033, 0x033, 0x033, 0x033, 0x033, 0x033, 0x033, 0x033, 0x01e}},
    {'1', 7, {0x00c, 0x00e, 0x00f, 0x00c, 0x00c, 0x00c, 0x00c, 0x00c, 0x00c, 0x03f}},
    {'2', 7, {0x01e, 0x033, 0x030, 0x030, 0x018, 0x00c, 0x006, 0x003, 0x003, 0x03f}},
    {'3', 7, {0x01e, 0x033, 0x030, 0x030, 0x01c, 0x030, 0x030, 0x030, 0x033, 0x01e}},
    {'4', 7, {0x018, 0x01c, 0x01e, 0x01b, 0x01b, 0x01b, 0x03f, 0x018, 0x018, 0x018}},
    {'5', 7, {0x03f, 0x003, 0x003, 0x003, 0x01f, 0x030, 0x030, 0x030, 0x033, 0x01e}},
    {'6', 7, {0x01e, 0x033, 0x003, 0x003, 0x01f, 0x033, 0x033, 0x033, 0x033, 0x01e}},
    {'7', 7, {0x03f, 0x030, 0x030, 0x018, 0x018, 0x00c, 0x00c, 0x006, 0x006, 0x006}},
    {'8', 7, {0x01e, 0x033, 0x033, 0x033, 0x01e, 0x033, 0x033, 0x033, 0x033, 0x01e}},
    {'9', 7, {0x01e, 0x033, 0x033, 0x033, 0x03e, 0x030, 0x030, 0x030, 0x033, 0x01e}},
    {'T', 9, {0x0ff, 0x018, 0x018, 0x018, 0x018, 0x018, 0x018, 0x018, 0x018, 0x018}},
    {'S', 8, {0x03e, 0x063, 0x003, 0x003, 0x01e, 0x030, 0x060, 0x060, 0x063, 0x03e}},
    {'=', 7, {0x000, 0x000, 0x000, 0x03f, 0x000, 0x03f, 0x000, 0x000, 0x000, 0x000}},
    {'i', 4, {0x003, 0x003, 0x000, 0x003, 0x003, 0x003, 0x003, 0x003, 0x003, 0x003}},
    {'l', 4, {0x003, 0x003, 0x003, 0x003, 0x003, 0x003, 0x003, 0x003, 0x003, 0x003}},
    {'f', 5, {0x00c, 0x006, 0x006, 0x00f, 0x006, 0x006, 0x006, 0x006, 0x006, 0x006}},
    {'t', 5, {0x000, 0x006, 0x006, 0x00f, 0x006, 0x006, 0x006, 0x006, 0x006, 0x00c}},
    {'m', 11, {0x000, 0x000, 0x000, 0x1bf, 0x333, 0x333, 0x333, 0x333, 0x333, 0x333}},
    {'e', 7, {0x000, 0x000, 0x000, 0x01e, 0x033, 0x033, 0x03f, 0x003, 0x033, 0x01e}},
    {'c', 7, {0x000, 0x000, 0x000, 0x01e, 0x033, 0x003, 0x003, 0x003, 0x033, 0x01e}},
    {'o', 7, {0x000, 0x000, 0x000, 0x01e, 0x033, 0x033, 0x033, 0x033, 0x033, 0x01e}},
    {'n', 7, {0x000, 0x000, 0x000, 0x01f, 0x033, 0x033, 0x033, 0x033, 0x033, 0x033}},
    {'d', 7, {0x030, 0x030, 0x030, 0x03e, 0x033, 0x033, 0x033, 0x033, 0x033, 0x03e}},
    {'s', 6, {0x000, 0x000, 0x000, 0x01e, 0x003, 0x003, 0x00e, 0x018, 0x018, 0x00f}},
    {' ', 4, {0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000}},
};

#define GDI_WINDOW_DC 0x7d000001u
#define GDI_CELL_H 16
#define GDI_CAP_TOP 3

static const struct gdi_glyph *system_glyph(char c)
{
    for (size_t i = 0; i < sizeof k_system_glyphs / sizeof k_system_glyphs[0]; i++)
        if (k_system_glyphs[i].ch == c) return &k_system_glyphs[i];
    return NULL;
}

void *GetDC(void *hwnd)
{
    (void)hwnd;
    return (void *)(uintptr_t)GDI_WINDOW_DC;
}

int ReleaseDC(void *hwnd, void *dc)
{
    (void)hwnd;
    return (uintptr_t)dc == GDI_WINDOW_DC;
}

int DrawTextA(void *dc, const char *s, int n, const int *rect, unsigned flags)
{
    (void)flags;
    if ((uintptr_t)dc != GDI_WINDOW_DC || !s || !rect) {
        set_err(ERR_INVALID_PARAMETER);
        return 0;
    }
    if (n < 0) n = (int)strlen(s);
    for (int i = 0; i < n; i++)
        if (!system_glyph(s[i])) {
            set_err(ERR_CALL_NOT_IMPLEMENTED);
            return 0;
        }
    int x = rect[0], top = rect[1], right = rect[2], bottom = rect[3];
    int low = top + GDI_CELL_H < bottom ? top + GDI_CELL_H : bottom;
    for (int i = 0; i < n && x < right; i++) {
        const struct gdi_glyph *g = system_glyph(s[i]);
        int end = x + g->advance < right ? x + g->advance : right;
        lom_native_dd_screen_fill(x, top, end, low, 0xffff);
        for (int row = 0; row < 10 && top + GDI_CAP_TOP + row < low; row++)
            for (int col = 0; x + col < end; col++)
                if (g->rows[row] >> col & 1) lom_native_dd_screen_fill(x + col, top + GDI_CAP_TOP + row, x + col + 1, top + GDI_CAP_TOP + row + 1, 0);
        x += g->advance;
    }
    lom_native_dd_screen_written();
    return GDI_CELL_H;
}

int MessageBeep(unsigned type)
{
    (void)type;
    return 1;
}

void *CreateDialogParamA(void *inst, const char *name, void *parent, void *proc, int init)
{
    (void)inst;
    (void)name;
    (void)parent;
    (void)proc;
    (void)init;
    set_err(ERR_NOT_SUPPORTED);
    return NULL;
}

int SendDlgItemMessageA(void *d, int id, unsigned m, unsigned w, int l)
{
    (void)d;
    (void)id;
    (void)m;
    (void)w;
    (void)l;
    return 0;
}

int SetDlgItemInt(void *d, int id, unsigned v, int s)
{
    (void)d;
    (void)id;
    (void)v;
    (void)s;
    return 0;
}

int GetDlgItemTextA(void *d, int id, char *buf, int n)
{
    (void)d;
    (void)id;
    if (buf && n > 0) buf[0] = 0;
    return 0;
}

static int w32_msgbox(void *w, const char *text, const char *cap, unsigned type)
{
    (void)w;
    return lom_game_msgbox(text, cap, type);
}

static void *tok_active_window(void) { return NULL; }

static void *tok_last_active_popup(void *w) { return w; }

void *LoadLibraryA(const char *name)
{
    if (!name) {
        set_err(ERR_INVALID_PARAMETER);
        return NULL;
    }
    if (!strcasecmp(name, "USER32.DLL") || !strcasecmp(name, "USER32")) return tok(MOD_USER32);
    set_err(ERR_MOD_NOT_FOUND);
    return NULL;
}

void *GetProcAddress(void *m, const char *name)
{
    void *p = NULL;
    if (low(m) == MOD_USER32 && (uintptr_t)name >= 0x10000) {
        if (!strcmp(name, "MessageBoxA")) p = (void *)w32_msgbox;
        else if (!strcmp(name, "GetActiveWindow")) p = (void *)tok_active_window;
        else if (!strcmp(name, "GetLastActivePopup")) p = (void *)tok_last_active_popup;
    }
    if (!p) set_err(ERR_PROC_NOT_FOUND);
    return p;
}

int FreeLibrary(void *m)
{
    if (low(m) == MOD_USER32) return 1;
    set_err(ERR_INVALID_HANDLE);
    return 0;
}

int GetModuleHandleA(const char *name)
{
    if (!name) return (int)MOD_EXE;
    if (!strcasecmp(name, "KERNEL32") || !strcasecmp(name, "KERNEL32.DLL")) return (int)MOD_KERNEL32;
    const char *b = strrchr(name, '\\');
    const char *u = strrchr(name, '/');
    if (u && (!b || u > b)) b = u;
    b = b ? b + 1 : name;
    const char *e = lom_core_exe_name();
    if (e && *e && !strcasecmp(b, e)) return (int)MOD_EXE;
    set_err(ERR_MOD_NOT_FOUND);
    return 0;
}

int GetComputerNameA(char *buf, unsigned long *size)
{
    static const char name[] = "LOMHOST";
    if (!buf || !size) {
        set_err(ERR_INVALID_PARAMETER);
        return 0;
    }
    if (*size < sizeof name) {
        *size = sizeof name;
        set_err(ERR_BUFFER_OVERFLOW);
        return 0;
    }
    memcpy(buf, name, sizeof name);
    *size = sizeof name - 1;
    return 1;
}

int ShellExecuteExA(void *sei)
{
    set_err(sei ? ERR_NO_ASSOCIATION : ERR_INVALID_PARAMETER);
    return 0;
}

static int thread_main(void *p)
{
    struct thr *t = p;
    t->code = t->fn(t->arg);
    t->done = 1;
    lom_event_set(t->ev);
    return 0;
}

void *CreateThread(void *sa, unsigned stack, void *fn, void *arg, unsigned flags, unsigned *tid)
{
    (void)sa;
    (void)stack;
    if (!fn || (flags & 4)) {
        set_err(ERR_INVALID_PARAMETER);
        return NULL;
    }
    struct thr *t = calloc(1, sizeof *t);
    if (!t) {
        set_err(ERR_NOT_ENOUGH_MEMORY);
        return NULL;
    }
    t->ev = lom_event_create(true, false);
    t->fn = (uint32_t (*)(void *))fn;
    t->arg = arg;
    if (!t->ev) {
        free(t);
        set_err(ERR_NOT_ENOUGH_MEMORY);
        return NULL;
    }
    pthread_mutex_lock(&g_mx);
    t->next = g_thr;
    g_thr = t;
    if (tid) *tid = ++g_thr_id;
    pthread_mutex_unlock(&g_mx);
    if (!lom_thread_start(thread_main, t)) {
        t->done = 1;
        t->code = 0;
        set_err(ERR_NOT_ENOUGH_MEMORY);
        return NULL;
    }
    return t->ev;
}

int GetExitCodeThread(void *h, unsigned long *code)
{
    struct thr *t;
    pthread_mutex_lock(&g_mx);
    for (t = g_thr; t && (void *)t->ev != h; t = t->next) {
    }
    pthread_mutex_unlock(&g_mx);
    if (!t || !code) {
        set_err(ERR_INVALID_HANDLE);
        return 0;
    }
    *code = t->done ? t->code : STILL_ACTIVE;
    return 1;
}

static void tm_unlink(struct tm_ent *e)
{
    for (struct tm_ent **pp = &g_tm; *pp; pp = &(*pp)->next)
        if (*pp == e) {
            *pp = e->next;
            break;
        }
}

static void tm_fire(void *u)
{
    struct tm_ent *e = u;
    if (e->dead) return;
    if (!(e->flags & TIME_PERIODIC)) {
        if (__atomic_exchange_n(&e->dead, 1, __ATOMIC_SEQ_CST)) return;
        pthread_mutex_lock(&g_mx);
        tm_unlink(e);
        pthread_mutex_unlock(&g_mx);
        e->cb(e->id, 0, e->user, 0, 0);
        lom_timer_stop(e->t);
        free(e);
        return;
    }
    e->cb(e->id, 0, e->user, 0, 0);
}

unsigned timeSetEvent(unsigned delay, unsigned res, w32_timecb cb, unsigned long user, unsigned flags)
{
    (void)res;
    if (!cb || !delay || (flags & TIME_EVENT_MASK)) return 0;
    struct tm_ent *e = calloc(1, sizeof *e);
    if (!e) return 0;
    e->cb = cb;
    e->user = user;
    e->flags = flags;
    pthread_mutex_lock(&g_mx);
    e->id = g_tm_next++;
    if (!g_tm_next) g_tm_next = 1;
    e->next = g_tm;
    g_tm = e;
    pthread_mutex_unlock(&g_mx);
    e->t = lom_timer_start(delay, tm_fire, e);
    if (e->t) return e->id;
    pthread_mutex_lock(&g_mx);
    tm_unlink(e);
    pthread_mutex_unlock(&g_mx);
    free(e);
    return 0;
}

unsigned timeKillEvent(unsigned id)
{
    struct tm_ent *found = NULL;
    pthread_mutex_lock(&g_mx);
    for (struct tm_ent **pp = &g_tm; *pp; pp = &(*pp)->next)
        if ((*pp)->id == id) {
            found = *pp;
            *pp = found->next;
            break;
        }
    pthread_mutex_unlock(&g_mx);
    if (!found) return 97;
    __atomic_store_n(&found->dead, 1, __ATOMIC_SEQ_CST);
    lom_timer_stop(found->t);
    free(found);
    return 0;
}
