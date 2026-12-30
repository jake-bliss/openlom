#include "lom_platform.h"
#include "lom_internal.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

static struct {
    SDL_Window *win;
    bool video, open, visible, iconic, active, headless, alt_digit;
    SDL_ThreadID owner;
    uintptr_t native;
    bool presenter;
    int mode;
} W;

static int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

void lom_view_rect(int ww, int wh, int *vx, int *vy, int *vw, int *vh)
{
    int w, h;
    if (ww <= 0 || wh <= 0) {
        *vx = *vy = *vw = *vh = 0;
        return;
    }
    if ((long)ww * LOM_SCREEN_H >= (long)wh * LOM_SCREEN_W) {
        h = wh;
        w = (int)((long)wh * LOM_SCREEN_W / LOM_SCREEN_H);
    } else {
        w = ww;
        h = (int)((long)ww * LOM_SCREEN_H / LOM_SCREEN_W);
    }
    *vw = w;
    *vh = h;
    *vx = (ww - w) / 2;
    *vy = (wh - h) / 2;
}

void lom_window_to_logical(float px, float py, int ww, int wh, int *x, int *y)
{
    int vx, vy, vw, vh;
    lom_view_rect(ww, wh, &vx, &vy, &vw, &vh);
    if (vw <= 0 || vh <= 0) {
        *x = *y = 0;
        return;
    }
    *x = clampi((int)(((px - (float)vx) * LOM_SCREEN_W) / (float)vw), 0, LOM_SCREEN_W - 1);
    *y = clampi((int)(((py - (float)vy) * LOM_SCREEN_H) / (float)vh), 0, LOM_SCREEN_H - 1);
}

#ifdef _WIN32
static void (*g_session_end)(void);

/* SDL ignores the end of a Windows session, which kills the process without running any exit path. */
static LRESULT CALLBACK session_window(HWND window, UINT message, WPARAM wp, LPARAM lp)
{
    if (message == WM_ENDSESSION && wp && g_session_end) g_session_end();
    return DefWindowProcW(window, message, wp, lp);
}

void lom_on_session_end(void (*fn)(void))
{
    static HWND window;
    g_session_end = fn;
    if (window) return;
    WNDCLASSW c = {0};
    c.lpfnWndProc = session_window;
    c.hInstance = GetModuleHandleW(NULL);
    c.lpszClassName = L"openlom_end";
    RegisterClassW(&c);
    window = CreateWindowExW(0, c.lpszClassName, L"", WS_OVERLAPPED, 0, 0, 0, 0, NULL, NULL, c.hInstance, NULL);
}
#endif

void lom_window_set_presenter(bool sdl_presents) { W.presenter = sdl_presents; }
bool lom_window_presents(void) { return W.presenter; }

void lom_window_map_mouse(float px, float py, int ww, int wh, int *x, int *y)
{
    if (W.presenter) {
        lom_window_to_logical(px, py, ww, wh, x, y);
        return;
    }
    *x = clampi((int)px, 0, LOM_SCREEN_W - 1);
    *y = clampi((int)py, 0, LOM_SCREEN_H - 1);
}

void lom_window_startup(uint32_t window)
{
    lom_window_activate();
    lom_msg_send(window, LOM_WM_ACTIVATEAPP, 1, 0);
    lom_msg_send(window, LOM_WM_SETFOCUS, 0, 0);
}

void lom_logical_to_window(int x, int y, int ww, int wh, float *px, float *py)
{
    int vx, vy, vw, vh;
    lom_view_rect(ww, wh, &vx, &vy, &vw, &vh);
    *px = (float)vx + ((float)x + 0.5f) * (float)vw / LOM_SCREEN_W;
    *py = (float)vy + ((float)y + 0.5f) * (float)vh / LOM_SCREEN_H;
}

static bool g_prefer_headless;

void lom_window_prefer_headless(bool on) { g_prefer_headless = on; }

static bool video_up(bool headless)
{
    if (W.video) return true;
    headless = headless || g_prefer_headless;
    if (headless) SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
    if (SDL_InitSubSystem(SDL_INIT_VIDEO)) {
        W.video = true;
        W.owner = SDL_GetCurrentThreadID();
        return true;
    }
    if (!headless) {
        SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
        if (SDL_InitSubSystem(SDL_INIT_VIDEO)) {
            W.video = true;
            W.owner = SDL_GetCurrentThreadID();
            return true;
        }
    }
    return false;
}

int lom_display_size(int *w, int *h)
{
    if (!video_up(false)) return LOM_E_FAIL;
    SDL_DisplayID d = SDL_GetPrimaryDisplay();
    SDL_Rect r;
    if (!d || !SDL_GetDisplayBounds(d, &r) || r.w <= 0 || r.h <= 0) return LOM_E_FAIL;
    *w = r.w;
    *h = r.h;
    return LOM_OK;
}

void *lom_window_sdl(void) { return W.win; }

static void host_capture(bool on) { if (W.video) SDL_CaptureMouse(on); }

static void host_cursor(bool visible)
{
    if (!W.video) return;
    if (visible) SDL_ShowCursor();
    else SDL_HideCursor();
}

static void host_warp(int x, int y)
{
    if (!W.win) return;
    int ww, wh;
    float px, py;
    SDL_GetWindowSize(W.win, &ww, &wh);
    lom_logical_to_window(x, y, ww, wh, &px, &py);
    SDL_WarpMouseInWindow(W.win, px, py);
}

int lom_window_open(const lom_window_desc *d)
{
    if (W.open) return LOM_E_FAIL;
    if (!video_up(d->headless)) {
        lom_log(1, "video init failed (headless %d): %s", d->headless, SDL_GetError());
        return LOM_E_FAIL;
    }
    int w = d->w, h = d->h;
    if ((w <= 0 || h <= 0) && d->mode == LOM_WIN_BORDERLESS && lom_display_size(&w, &h) != LOM_OK) w = h = 0;
    if (w <= 0 || h <= 0) {
        w = LOM_SCREEN_W;
        h = LOM_SCREEN_H;
    }
    SDL_WindowFlags wf = 0;
    if (d->mode == LOM_WIN_WINDOWED) {
        wf = SDL_WINDOW_RESIZABLE;
        w = LOM_SCREEN_W;
        h = LOM_SCREEN_H;
    } else if (d->mode == LOM_WIN_FULLSCREEN) {
        wf = SDL_WINDOW_FULLSCREEN;
    } else {
        wf = SDL_WINDOW_BORDERLESS;
    }
    wf |= SDL_WINDOW_HIDDEN;
    SDL_PropertiesID p = SDL_CreateProperties();
    SDL_SetStringProperty(p, SDL_PROP_WINDOW_CREATE_TITLE_STRING, d->title ? d->title : "Lords of Magic");
    SDL_SetNumberProperty(p, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, w);
    SDL_SetNumberProperty(p, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, h);
    if (d->mode == LOM_WIN_BORDERLESS) {
        SDL_SetNumberProperty(p, SDL_PROP_WINDOW_CREATE_X_NUMBER, d->x);
        SDL_SetNumberProperty(p, SDL_PROP_WINDOW_CREATE_Y_NUMBER, d->y);
    }
    SDL_SetNumberProperty(p, SDL_PROP_WINDOW_CREATE_FLAGS_NUMBER, (Sint64)wf);
    W.win = SDL_CreateWindowWithProperties(p);
    SDL_DestroyProperties(p);
    if (!W.win) {
        lom_log(1, "window create failed (headless %d): %s", d->headless, SDL_GetError());
        if (d->headless) return LOM_E_FAIL;
        SDL_QuitSubSystem(SDL_INIT_VIDEO);
        W.video = false;
        lom_window_desc again = *d;
        again.headless = true;
        return lom_window_open(&again);
    }
    W.native = 0;
#ifdef _WIN32
    HWND hw = (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(W.win), SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
    W.native = (uintptr_t)hw;
#endif
    W.mode = d->mode;
    W.headless = d->headless;
    W.open = true;
#ifdef SDL_PLATFORM_WINDOWS
    lom_log(LOM_LOG_INFO, "video driver %s%s", SDL_GetCurrentVideoDriver(), d->headless ? " (headless)" : "");
#endif
    W.visible = false;
    W.iconic = false;
    W.active = false;
    SDL_StartTextInput(W.win);
    lom_input_host host = {host_capture, host_warp, host_cursor};
    lom_input_set_host(&host);
    lom_input_set_window(LOM_WINDOW_MAIN);
    return LOM_OK;
}

void lom_window_close(void)
{
    if (!W.open) return;
    lom_input_set_host(NULL);
    SDL_DestroyWindow(W.win);
    W.win = NULL;
    W.open = W.visible = W.iconic = W.active = false;
    W.native = 0;
}

bool lom_window_is_open(void) { return W.open; }
uintptr_t lom_window_native(void) { return W.native; }
bool lom_window_visible(void) { return W.open && W.visible; }
bool lom_window_iconic(void) { return W.open && W.iconic; }
bool lom_window_active(void) { return W.open && W.active; }

void lom_window_activate(void)
{
    if (!W.open) return;
    if (W.iconic) {
        W.iconic = false;
        SDL_RestoreWindow(W.win);
    }
    W.visible = true;
    W.active = true;
    SDL_ShowWindow(W.win);
    SDL_RaiseWindow(W.win);
}

int lom_window_show(int state)
{
    if (!W.open) return LOM_E_ARG;
    bool was = W.visible;
    switch (state) {
    case 0:
        W.visible = false;
        W.active = false;
        SDL_HideWindow(W.win);
        break;
    case 2:
    case 6:
    case 7:
        W.visible = true;
        W.iconic = true;
        if (state != 7) W.active = false;
        SDL_MinimizeWindow(W.win);
        break;
    case 4:
    case 8:
        W.visible = true;
        SDL_ShowWindow(W.win);
        break;
    default:
        W.visible = true;
        if (W.iconic) {
            W.iconic = false;
            SDL_RestoreWindow(W.win);
        }
        SDL_ShowWindow(W.win);
        W.active = true;
        break;
    }
    return was ? 1 : 0;
}

static int vk_of(SDL_Scancode sc)
{
    if (sc >= SDL_SCANCODE_A && sc <= SDL_SCANCODE_Z) return 'A' + (sc - SDL_SCANCODE_A);
    if (sc >= SDL_SCANCODE_1 && sc <= SDL_SCANCODE_9) return '1' + (sc - SDL_SCANCODE_1);
    if (sc == SDL_SCANCODE_0) return '0';
    if (sc >= SDL_SCANCODE_F1 && sc <= SDL_SCANCODE_F12) return 0x70 + (sc - SDL_SCANCODE_F1);
    if (sc >= SDL_SCANCODE_KP_1 && sc <= SDL_SCANCODE_KP_9) return 0x61 + (sc - SDL_SCANCODE_KP_1);
    switch (sc) {
    case SDL_SCANCODE_KP_0: return 0x60;
    case SDL_SCANCODE_KP_MULTIPLY: return 0x6a;
    case SDL_SCANCODE_KP_PLUS: return 0x6b;
    case SDL_SCANCODE_KP_MINUS: return 0x6d;
    case SDL_SCANCODE_KP_PERIOD: return 0x6e;
    case SDL_SCANCODE_KP_DIVIDE: return 0x6f;
    case SDL_SCANCODE_KP_ENTER: return 0x0d;
    case SDL_SCANCODE_RETURN: return 0x0d;
    case SDL_SCANCODE_ESCAPE: return 0x1b;
    case SDL_SCANCODE_BACKSPACE: return 0x08;
    case SDL_SCANCODE_TAB: return 0x09;
    case SDL_SCANCODE_SPACE: return 0x20;
    case SDL_SCANCODE_PAGEUP: return 0x21;
    case SDL_SCANCODE_PAGEDOWN: return 0x22;
    case SDL_SCANCODE_END: return 0x23;
    case SDL_SCANCODE_HOME: return 0x24;
    case SDL_SCANCODE_LEFT: return 0x25;
    case SDL_SCANCODE_UP: return 0x26;
    case SDL_SCANCODE_RIGHT: return 0x27;
    case SDL_SCANCODE_DOWN: return 0x28;
    case SDL_SCANCODE_INSERT: return 0x2d;
    case SDL_SCANCODE_DELETE: return 0x2e;
    case SDL_SCANCODE_PAUSE: return 0x13;
    case SDL_SCANCODE_CAPSLOCK: return 0x14;
    case SDL_SCANCODE_NUMLOCKCLEAR: return 0x90;
    case SDL_SCANCODE_SCROLLLOCK: return 0x91;
    case SDL_SCANCODE_PRINTSCREEN: return 0x2c;
    case SDL_SCANCODE_SEMICOLON: return 0xba;
    case SDL_SCANCODE_EQUALS: return 0xbb;
    case SDL_SCANCODE_COMMA: return 0xbc;
    case SDL_SCANCODE_MINUS: return 0xbd;
    case SDL_SCANCODE_PERIOD: return 0xbe;
    case SDL_SCANCODE_SLASH: return 0xbf;
    case SDL_SCANCODE_GRAVE: return 0xc0;
    case SDL_SCANCODE_LEFTBRACKET: return 0xdb;
    case SDL_SCANCODE_BACKSLASH: return 0xdc;
    case SDL_SCANCODE_RIGHTBRACKET: return 0xdd;
    case SDL_SCANCODE_APOSTROPHE: return 0xde;
    case SDL_SCANCODE_LSHIFT: case SDL_SCANCODE_RSHIFT: return LOM_VK_SHIFT;
    case SDL_SCANCODE_LCTRL: case SDL_SCANCODE_RCTRL: return LOM_VK_CONTROL;
    case SDL_SCANCODE_LALT: case SDL_SCANCODE_RALT: return LOM_VK_MENU;
    default: return 0;
    }
}

static void win_size(int *w, int *h)
{
    *w = LOM_SCREEN_W;
    *h = LOM_SCREEN_H;
    if (W.win) SDL_GetWindowSize(W.win, w, h);
}

static void pump_apply(const lom_tape_input_ev *e)
{
    switch (e->kind) {
    case LOM_EV_CLOSE:
        lom_request_quit();
        lom_input_close();
        break;
    case LOM_EV_MOVE:
        lom_input_mouse_move(e->a, e->b);
        break;
    case LOM_EV_BUTTON:
        lom_input_mouse_button(e->a, e->b != 0, e->c, e->d, e->e);
        break;
    case LOM_EV_KEY:
        lom_input_key(e->a, e->b != 0, e->c != 0);
        break;
    case LOM_EV_CHAR:
        lom_input_char((unsigned)e->a);
        break;
    case LOM_EV_FOCUS:
        W.active = e->a != 0;
        lom_input_focus(e->a != 0);
        lom_audio_set_focus(e->a != 0);
        break;
    case LOM_EV_EXPOSE:
        lom_input_expose();
        break;
    case LOM_EV_SIZE:
        W.iconic = e->a != 0;
        lom_input_size(e->a != 0);
        break;
    }
}

void lom_pump_emit(lom_tape_input_ev e)
{
    lom_tape_input_record(&e, lom_frame_count());
    pump_apply(&e);
}

void lom_pump_text(const char *utf8)
{
    char ansi[256];
    lom_utf8_to_ansi(utf8, ansi, sizeof ansi);
    for (const unsigned char *p = (const unsigned char *)ansi; *p; p++)
        if (*p >= 0x20 && *p != 0x7f) lom_pump_emit((lom_tape_input_ev){LOM_EV_CHAR, *p, 0, 0, 0, 0});
}

int (*lom_net_hook)(unsigned event_type);

void lom_pump(void)
{
    if (!W.video || SDL_GetCurrentThreadID() != W.owner) return;
    if (lom_net_hook) lom_net_hook(0);
    SDL_Event e;
    int ww, wh, x, y;
    bool replay = lom_tape_mode() == LOM_TAPE_REPLAY;
    if (replay) {
        lom_tape_input_ev ev;
        while (lom_tape_input_poll(lom_frame_count(), &ev)) pump_apply(&ev);
    }
#ifdef LOM_TEST_HOOKS
    else lom_drive_script();
#endif
    { int cw, ch; win_size(&cw, &ch); lom_drive_run(cw, ch); }
    lom_tape_stats ts;
    lom_tape_stats_get(&ts);
    bool live_in = !replay || ts.exhausted;
    while (SDL_PollEvent(&e)) {
        if (!live_in && e.type != SDL_EVENT_QUIT && e.type != SDL_EVENT_WINDOW_CLOSE_REQUESTED) continue;
        if (lom_net_hook && lom_net_hook(e.type)) continue;
        win_size(&ww, &wh);
        switch (e.type) {
        case SDL_EVENT_QUIT:
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            lom_pump_emit((lom_tape_input_ev){LOM_EV_CLOSE, 0, 0, 0, 0, 0});
            break;
        case SDL_EVENT_MOUSE_MOTION:
            lom_window_map_mouse(e.motion.x, e.motion.y, ww, wh, &x, &y);
            lom_drive_record_move(x, y);
            lom_pump_emit((lom_tape_input_ev){LOM_EV_MOVE, x, y, 0, 0, 0});
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP:
            lom_window_map_mouse(e.button.x, e.button.y, ww, wh, &x, &y);
            lom_drive_record("%s %d %d %c", e.type == SDL_EVENT_MOUSE_BUTTON_DOWN ? "down" : "up", x, y, e.button.button == SDL_BUTTON_RIGHT ? 'r' : 'l');
#ifdef _WIN32
            if (e.type == SDL_EVENT_MOUSE_BUTTON_UP) {
                static int ups;
                if (ups < 5000 && ++ups)
                    lom_log(LOM_LOG_INFO, "trail: mouse up %d %d %s", x, y, e.button.button == SDL_BUTTON_RIGHT ? "right" : "left");
            }
#endif
            lom_pump_emit((lom_tape_input_ev){LOM_EV_BUTTON, e.button.button == SDL_BUTTON_LEFT ? 0 : e.button.button == SDL_BUTTON_RIGHT ? 1 : 2,
                                          e.type == SDL_EVENT_MOUSE_BUTTON_DOWN, e.button.clicks, x, y});
            break;
        case SDL_EVENT_KEY_DOWN:
        case SDL_EVENT_KEY_UP: {
            int vk = vk_of(e.key.scancode);
            if (e.type == SDL_EVENT_KEY_DOWN)
                W.alt_digit = (e.key.mod & SDL_KMOD_ALT) && !(e.key.mod & SDL_KMOD_CTRL) &&
                            e.key.scancode >= SDL_SCANCODE_1 && e.key.scancode <= SDL_SCANCODE_0;
            lom_drive_record("%s %s", e.type == SDL_EVENT_KEY_DOWN ? "keydown" : "keyup", SDL_GetScancodeName(e.key.scancode));
            if (vk) lom_pump_emit((lom_tape_input_ev){LOM_EV_KEY, vk, e.type == SDL_EVENT_KEY_DOWN, e.key.repeat, 0, 0});
            break;
        }
        case SDL_EVENT_TEXT_INPUT:
            lom_drive_record("text %s", e.text.text);
            if (!W.alt_digit) lom_pump_text(e.text.text);
            break;
        case SDL_EVENT_WINDOW_FOCUS_GAINED:
            lom_pump_emit((lom_tape_input_ev){LOM_EV_FOCUS, 1, 0, 0, 0, 0});
            break;
        case SDL_EVENT_WINDOW_FOCUS_LOST:
            lom_pump_emit((lom_tape_input_ev){LOM_EV_FOCUS, 0, 0, 0, 0, 0});
            break;
        case SDL_EVENT_WINDOW_EXPOSED:
            lom_pump_emit((lom_tape_input_ev){LOM_EV_EXPOSE, 0, 0, 0, 0, 0});
            break;
        case SDL_EVENT_WINDOW_MINIMIZED:
            lom_pump_emit((lom_tape_input_ev){LOM_EV_SIZE, 1, 0, 0, 0, 0});
            break;
        case SDL_EVENT_WINDOW_RESTORED:
            lom_pump_emit((lom_tape_input_ev){LOM_EV_SIZE, 0, 0, 0, 0, 0});
            break;
        default:
            break;
        }
    }
}
