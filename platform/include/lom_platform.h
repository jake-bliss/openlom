#ifndef LOM_PLATFORM_H
#define LOM_PLATFORM_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define LOM_OK 0
#define LOM_E_UNSUPPORTED (-1)
#define LOM_E_FAIL (-2)
#define LOM_E_ARG (-3)
#define LOM_E_NOENT (-4)
#define LOM_E_NOPATH (-5)
#define LOM_E_EXIST (-6)
#define LOM_E_ACCESS (-7)
#define LOM_E_IO (-8)
#define LOM_E_MORE (-9)
#define LOM_E_RECT (-10)
#define LOM_E_NAME (-11)

#define LOM_SCREEN_W 640
#define LOM_SCREEN_H 480

typedef struct lom_surface lom_surface;

typedef enum {
    LOM_PIX_RGB565 = 1,
    LOM_PIX_RGB555 = 2,
    LOM_PIX_INDEXED8 = 3
} lom_pixfmt;

typedef struct {
    int x, y, w, h;
} lom_rect;

typedef struct {
    const char *title;
    bool fullscreen;
    bool vsync;
    bool headless;
    bool nearest;
    const char *record_path;
    const char *replay_path;
    const char *overlay_pack_path;
    uint32_t ticks_origin;
    const char *exe_name;
    int window_mode;
} lom_config;

#define LOM_WIN_BORDERLESS 0
#define LOM_WIN_WINDOWED 1
#define LOM_WIN_FULLSCREEN 2

int lom_init(const lom_config *cfg);
void lom_shutdown(void);
int lom_core_init(const lom_config *cfg);
void lom_core_shutdown(void);
bool lom_quit_requested(void);
void lom_request_quit(void);

lom_surface *lom_surface_create(int w, int h, lom_pixfmt fmt);
void lom_surface_destroy(lom_surface *s);
int lom_surface_lock(lom_surface *s, void **pixels, int *pitch);
int lom_surface_unlock(lom_surface *s);
int lom_surface_set_palette(lom_surface *s, const uint8_t rgb[256 * 3]);
int lom_surface_set_colorkey(lom_surface *s, bool enabled, uint32_t key);
void lom_surface_size(const lom_surface *s, int *w, int *h);
lom_pixfmt lom_surface_format(const lom_surface *s);

#define LOM_BLT_SRCKEY 1u
#define LOM_BLT_MIRROR_LR 2u
#define LOM_BLT_MIRROR_UD 4u
#define LOM_BLT_FILL 8u
#define LOM_BLT_KEYOVERRIDE 16u
int lom_surface_set_colorkey_range(lom_surface *s, bool enabled, uint32_t lo, uint32_t hi);
int lom_surface_fill(lom_surface *dst, const lom_rect *dst_rect, uint32_t value);
int lom_blt_ex(lom_surface *dst, const lom_rect *dst_rect, lom_surface *src, const lom_rect *src_rect, unsigned flags, uint32_t key_lo, uint32_t key_hi, uint32_t fill);
int lom_surface_pitch(const lom_surface *s);
const void *lom_surface_pixels(const lom_surface *s);
uint64_t lom_surface_hash(const lom_surface *s);
int lom_gfx_ensure(bool headless, bool nearest);
int lom_present_dump(lom_surface *frame, const char *path);
int lom_blt_fast(lom_surface *dst, int x, int y, lom_surface *src, const lom_rect *src_rect, unsigned flags);
int lom_blt(lom_surface *dst, const lom_rect *dst_rect, lom_surface *src, const lom_rect *src_rect, unsigned flags);
int lom_present(lom_surface *frame);

typedef struct {
    void (*on_frame)(void *user, const void *pixels, int pitch, lom_pixfmt fmt);
    const void *(*present_frame)(void *user, const void *pixels, int pitch, int *out_pitch);
    void (*on_draw)(void *user, void *renderer_opaque);
    void (*on_blt)(void *user, const lom_surface *dst, const lom_surface *src, const lom_rect *src_rect, int x, int y, unsigned flags);
    void (*on_lock)(void *user, const lom_surface *s);
    void (*on_unlock)(void *user, const lom_surface *s);
    void *user;
} lom_gfx_observer;

void lom_set_gfx_observer(const lom_gfx_observer *obs);

typedef struct {
    uint32_t message;
    uintptr_t wparam;
    intptr_t lparam;
    uint32_t time;
    int32_t x, y;
    uint32_t window;
} lom_msg;

enum {
    LOM_WM_DESTROY = 0x0002, LOM_WM_SIZE = 0x0005, LOM_WM_SETFOCUS = 0x0007, LOM_WM_KILLFOCUS = 0x0008,
    LOM_WM_PAINT = 0x000f, LOM_WM_CLOSE = 0x0010, LOM_WM_QUIT = 0x0012, LOM_WM_ACTIVATEAPP = 0x001c,
    LOM_WM_KEYDOWN = 0x0100, LOM_WM_KEYUP = 0x0101, LOM_WM_CHAR = 0x0102, LOM_WM_SYSKEYDOWN = 0x0104, LOM_WM_SYSKEYUP = 0x0105,
    LOM_WM_COMMAND = 0x0111,
    LOM_WM_MOUSEMOVE = 0x0200, LOM_WM_LBUTTONDOWN = 0x0201, LOM_WM_LBUTTONUP = 0x0202, LOM_WM_LBUTTONDBLCLK = 0x0203,
    LOM_WM_RBUTTONDOWN = 0x0204, LOM_WM_RBUTTONUP = 0x0205, LOM_WM_RBUTTONDBLCLK = 0x0206
};

#define LOM_MK_LBUTTON 1u
#define LOM_MK_RBUTTON 2u
#define LOM_MK_SHIFT 4u
#define LOM_MK_CONTROL 8u
#define LOM_MK_MBUTTON 16u

#define LOM_VK_SHIFT 0x10
#define LOM_VK_CONTROL 0x11
#define LOM_VK_MENU 0x12

#define LOM_WINDOW_ANY 0u
#define LOM_WINDOW_THREAD 0xffffffffu
#define LOM_WINDOW_MAIN 1u

typedef intptr_t (*lom_msg_dispatch_fn)(const lom_msg *m, void *user);

typedef struct {
    int x, y, w, h;
    int mode;
    bool headless;
    const char *title;
} lom_window_desc;

typedef struct {
    void (*capture)(bool on);
    void (*warp)(int x, int y);
    void (*cursor)(bool visible);
} lom_input_host;

void lom_pump(void);
bool lom_msg_peek_w(lom_msg *out, uint32_t window, uint32_t lo, uint32_t hi, bool remove);
bool lom_msg_get(lom_msg *out, uint32_t window, uint32_t lo, uint32_t hi);
bool lom_msg_peek(lom_msg *out, uint32_t min_msg, uint32_t max_msg, bool remove);
bool lom_msg_post(const lom_msg *m);
bool lom_msg_post_to(uint32_t window, uint32_t message, uintptr_t wparam, intptr_t lparam);
void lom_msg_post_quit(int code);
intptr_t lom_msg_send(uint32_t window, uint32_t message, uintptr_t wparam, intptr_t lparam);
void lom_msg_send_queued(uint32_t window, uint32_t message, uintptr_t wparam, intptr_t lparam);
void lom_msg_set_dispatcher(lom_msg_dispatch_fn fn, void *user);
void lom_msg_validate(uint32_t window);
void lom_msg_invalidate(uint32_t window);
bool lom_msg_paint_pending(uint32_t window);
void lom_msg_purge_window(uint32_t window);
void lom_msg_clear(void);
size_t lom_msg_pending(void);

void lom_input_set_host(const lom_input_host *h);
void lom_input_mouse_move(int x, int y);
void lom_input_mouse_button(int button, bool down, int clicks, int x, int y);
void lom_input_key(int vk, bool down, bool repeat);
void lom_input_char(unsigned ch);
void lom_input_drop_char(unsigned ch);
void lom_input_focus(bool gained);
void lom_input_close(void);
void lom_input_size(bool minimized);
void lom_input_expose(void);
void lom_input_set_window(uint32_t window);

bool lom_key_state(int vk);
void lom_mouse_pos(int *x, int *y);
void lom_mouse_warp(int x, int y);
void lom_cursor_show(bool show);
int lom_cursor_display(bool show);
void lom_mouse_capture(bool on);
bool lom_mouse_captured(void);

int lom_window_open(const lom_window_desc *d);
void lom_window_close(void);
bool lom_window_is_open(void);
uintptr_t lom_window_native(void);
int lom_window_show(int state);
bool lom_window_visible(void);
bool lom_window_iconic(void);
bool lom_window_active(void);
void lom_window_activate(void);
void lom_window_prefer_headless(bool on);
int lom_display_size(int *w, int *h);
void lom_view_rect(int win_w, int win_h, int *vx, int *vy, int *vw, int *vh);
void lom_window_to_logical(float px, float py, int win_w, int win_h, int *x, int *y);
void lom_window_set_presenter(bool sdl_presents);
void lom_window_map_mouse(float px, float py, int win_w, int win_h, int *x, int *y);
void lom_window_startup(uint32_t window);
bool lom_msg_translate(const lom_msg *m);
void lom_logical_to_window(int x, int y, int win_w, int win_h, float *px, float *py);

enum {
    LOM_TICK_ANY = 0, LOM_TICK_GETTICKCOUNT = 1, LOM_TICK_TIMEGETTIME = 2, LOM_TICK_QPC = 3,
    LOM_TICK_SMK_PLAN = 4, LOM_TICK_SMK_START = 5, LOM_TICK_SMK_WAIT = 6, LOM_TICK_SMK_RESTART = 7
};
uint32_t lom_ticks_ms(void);
uint32_t lom_ticks_site(uint32_t site);
uint32_t lom_ticks_peek(void);
void lom_sleep_ms(uint32_t ms);

enum {
    LOM_GAME_SLEEP = 16, LOM_GAME_GALLOC, LOM_GAME_GFREE, LOM_GAME_GLOCK, LOM_GAME_GUNLOCK, LOM_GAME_GHANDLE, LOM_GAME_LFREE,
    LOM_GAME_MEMSTATUS, LOM_GAME_XCHG, LOM_GAME_SMALLOC, LOM_GAME_SMFREE, LOM_GAME_VALLOC, LOM_GAME_VFREE,
    LOM_GAME_GETLASTERR, LOM_GAME_DBGSTR, LOM_GAME_DBGBREAK, LOM_GAME_FMTMSG, LOM_GAME_MSGBOX, LOM_GAME_PTINRECT, LOM_GAME_GUID,
    LOM_GAME_CSINIT, LOM_GAME_CSENTER, LOM_GAME_CSLEAVE, LOM_GAME_CSDELETE, LOM_GAME_CEVENT, LOM_GAME_SETEVENT, LOM_GAME_RESETEVENT,
    LOM_GAME_WAIT, LOM_GAME_CLOSE
};
enum { LOM_GAME_GMEM_ZEROINIT = 0x40, LOM_GAME_SMEM_ZERO = 8, LOM_GAME_MEM_RELEASE = 0x8000, LOM_GAME_ERR_NOMEM = 8, LOM_GAME_FMT_ALLOCATE = 0x100, LOM_GAME_IDOK = 1 };
#if defined(_WIN32) && !defined(_WIN64)
#define LOM_GAME_STDCALL __stdcall
#else
#define LOM_GAME_STDCALL
#endif
uint32_t lom_game_ticks(uint32_t site);
void lom_game_sleep(uint32_t ms);
uint32_t lom_game_host_enter(uint32_t op, uint32_t arg);
extern void (*lom_game_host_flush)(int force);
void lom_game_host_leave(uint32_t saved, uint32_t err);
void *lom_game_galloc(uint32_t flags, size_t bytes);
void *lom_game_gfree(void *h);
void *lom_game_glock(void *h);
int lom_game_gunlock(void *h);
void *lom_game_ghandle(const void *p);
void *lom_game_lfree(void *h);
void lom_game_memstatus(void *ms);
int32_t lom_game_xchg(volatile int32_t *target, int32_t value);
void *LOM_GAME_STDCALL lom_game_smem_alloc(size_t bytes, const char *file, int line, uint32_t flags);
int LOM_GAME_STDCALL lom_game_smem_free(void *p, const char *file, int line, uint32_t flags);
extern void *const lom_game_smem_alloc_p;
extern void *const lom_game_smem_free_p;
void *lom_game_valloc(void *addr, size_t bytes, uint32_t type, uint32_t prot);
int lom_game_vfree(void *addr, size_t bytes, uint32_t type);
uint32_t lom_game_lasterr(void);
void lom_game_dbgstr(const char *s);
void lom_game_dbgbreak(void);
uint32_t lom_game_fmtmsg(uint32_t flags, const void *src, uint32_t id, uint32_t lang, char *buf, uint32_t size, void *args);
uint32_t lom_game_host_fmtmsg(uint32_t flags, const void *src, uint32_t id, uint32_t lang, char *buf, uint32_t size, void *args);
int32_t lom_game_msgbox(const char *text, const char *cap, uint32_t type);
int32_t lom_game_ptinrect(const void *r, int32_t x, int32_t y);
int32_t lom_game_guid(void *g);
void lom_game_cs_init(void *cs);
void lom_game_cs_enter(void *cs);
void lom_game_cs_leave(void *cs);
void lom_game_cs_delete(void *cs);
void *lom_game_event_create(void *sa, int32_t manual, int32_t initial, const char *name);
int32_t lom_game_event_set(void *h);
int32_t lom_game_event_reset(void *h);
uint32_t lom_game_wait(void *h, uint32_t ms);
int32_t lom_game_close(void *h);
void *lom_game_host_event_create(void *sa, int32_t manual, int32_t initial, const char *name);
int32_t lom_game_host_event_set(void *h);
int32_t lom_game_host_event_reset(void *h);
uint32_t lom_game_host_wait(void *h, uint32_t ms);
int32_t lom_game_host_close(void *h);
void *lom_game_createfile(const char *name, uint32_t access, uint32_t share, void *sa, uint32_t disp, uint32_t flags, void *tmpl);
void *lom_game_createmap(void *file, void *sa, uint32_t prot, uint32_t hi, uint32_t lo, const char *name);
void *lom_game_mapview(void *map, uint32_t access, uint32_t hi, uint32_t lo, uint32_t bytes);
int32_t lom_game_unmapview(const void *p);
uint32_t lom_game_filesize(void *h, uint32_t *hi);
int32_t lom_game_filetime(void *h, void *created, void *accessed, void *written);
int32_t lom_game_cmpfiletime(const void *a, const void *b);
int32_t lom_game_delfile(const char *name);
int32_t lom_game_mkdir(const char *name, void *sa);
uint32_t lom_game_tmppath(uint32_t n, char *buf);
uint32_t lom_game_tmpname(const char *dir, const char *prefix, uint32_t unique, char *out);
uint32_t lom_game_modpath(void *module, char *buf, uint32_t size);
uint32_t lom_game_drivetype(const char *root);
int32_t lom_game_diskfree(const char *root, uint32_t *spc, uint32_t *bps, uint32_t *free_clusters, uint32_t *total_clusters);
int32_t lom_game_regopen(uint32_t parent, const char *sub, uint32_t opt, uint32_t sam, uint32_t *out);
int32_t lom_game_regquery(uint32_t key, const char *name, uint32_t *res, uint32_t *type, uint8_t *data, uint32_t *cb);
int32_t lom_game_regclose(uint32_t key);
void *lom_game_host_createfile(const char *name, uint32_t access, uint32_t share, void *sa, uint32_t disp, uint32_t flags, void *tmpl);
void *lom_game_host_createmap(void *file, void *sa, uint32_t prot, uint32_t hi, uint32_t lo, const char *name);
void *lom_game_host_mapview(void *map, uint32_t access, uint32_t hi, uint32_t lo, uint32_t bytes);
int32_t lom_game_host_unmapview(const void *p);
uint32_t lom_game_host_filesize(void *h, uint32_t *hi);
int32_t lom_game_host_filetime(void *h, void *created, void *accessed, void *written);
int32_t lom_game_host_cmpfiletime(const void *a, const void *b);
int32_t lom_game_host_delfile(const char *name);
int32_t lom_game_host_mkdir(const char *name, void *sa);
uint32_t lom_game_host_tmppath(uint32_t n, char *buf);
uint32_t lom_game_host_tmpname(const char *dir, const char *prefix, uint32_t unique, char *out);
uint32_t lom_game_host_modpath(void *module, char *buf, uint32_t size);
uint32_t lom_game_host_drivetype(const char *root);
int32_t lom_game_host_diskfree(const char *root, uint32_t *spc, uint32_t *bps, uint32_t *free_clusters, uint32_t *total_clusters);
int32_t lom_game_host_regopen(uint32_t parent, const char *sub, uint32_t opt, uint32_t sam, uint32_t *out);
int32_t lom_game_host_regquery(uint32_t key, const char *name, uint32_t *res, uint32_t *type, uint8_t *data, uint32_t *cb);
int32_t lom_game_host_regclose(uint32_t key);

typedef void (*lom_timer_cb)(void *user);
typedef struct lom_timer lom_timer;
lom_timer *lom_timer_start(uint32_t period_ms, lom_timer_cb cb, void *user);
void lom_timer_stop(lom_timer *t);

typedef struct lom_mutex lom_mutex;
typedef struct lom_event lom_event;
typedef struct lom_thread lom_thread;
lom_mutex *lom_mutex_create(void);
void lom_mutex_lock(lom_mutex *m);
void lom_mutex_unlock(lom_mutex *m);
void lom_mutex_destroy(lom_mutex *m);
lom_event *lom_event_create(bool manual_reset, bool initial);
void lom_event_set(lom_event *e);
void lom_event_reset(lom_event *e);
bool lom_event_wait(lom_event *e, int32_t timeout_ms);
void lom_event_destroy(lom_event *e);
lom_thread *lom_thread_start(int (*fn)(void *), void *user);
int lom_thread_join(lom_thread *t);

typedef struct lom_voice lom_voice;
typedef struct {
    uint32_t rate;
    uint16_t channels;
    uint16_t bits;
} lom_audio_fmt;
#define LOM_VOICE_LOOP 1u
#define LOM_STATUS_PLAYING 1u
#define LOM_STATUS_LOOPING 4u

#define LOM_AUDIO_VIRTUAL 1u
#define LOM_VOICE_MIN_RATE 100u
#define LOM_VOICE_MAX_RATE 200000u
typedef struct {
    uint32_t voices, pcm_live;
    uint64_t frames_mixed;
    int open, virt;
    char driver[32];
} lom_audio_stats;

int lom_audio_open(uint32_t rate, uint16_t channels);
int lom_audio_open_ex(uint32_t rate, uint16_t channels, unsigned flags);
void lom_audio_close(void);
void lom_audio_set_clock(uint32_t (*fn)(void));
void lom_audio_set_focus(bool focused);
uint32_t lom_audio_pull(void *out_s16, uint32_t frames);
void lom_audio_stats_get(lom_audio_stats *out);
int lom_voice_set_frequency(lom_voice *v, uint32_t hz);
uint32_t lom_voice_frequency(lom_voice *v);
int lom_voice_set_position(lom_voice *v, uint32_t bytes);
int lom_voice_volume_mdb(lom_voice *v);
int lom_voice_pan(lom_voice *v);
uint32_t lom_voice_bytes(lom_voice *v);
lom_voice *lom_voice_create(const lom_audio_fmt *fmt, uint32_t bytes);
int lom_voice_lock(lom_voice *v, uint32_t off, uint32_t len, void **p1, uint32_t *n1, void **p2, uint32_t *n2);
int lom_voice_unlock(lom_voice *v, void *p1, uint32_t n1, void *p2, uint32_t n2);
int lom_voice_play(lom_voice *v, unsigned flags);
int lom_voice_stop(lom_voice *v);
uint32_t lom_voice_status(lom_voice *v);
int lom_voice_position(lom_voice *v, uint32_t *play, uint32_t *write);
int lom_voice_set_volume_mdb(lom_voice *v, int mdb);
int lom_voice_set_pan(lom_voice *v, int pan);
void lom_voice_set_global_focus(lom_voice *v, bool on);
lom_voice *lom_voice_duplicate(lom_voice *v);
void lom_voice_release(lom_voice *v);

typedef struct lom_file lom_file;
typedef struct lom_archive lom_archive;
typedef struct lom_afile lom_afile;

#define LOM_OPEN_READ 1u
#define LOM_OPEN_WRITE 2u
#define LOM_OPEN_DELETE_ON_CLOSE 4u
#define LOM_CREATE_NEW 1
#define LOM_CREATE_ALWAYS 2
#define LOM_OPEN_EXISTING 3
#define LOM_OPEN_ALWAYS 4
#define LOM_TRUNCATE_EXISTING 5
#define LOM_S_EXISTED 1
#define LOM_SEEK_SET 0
#define LOM_SEEK_CUR 1
#define LOM_SEEK_END 2
#define LOM_ATTR_DIR 0x10u
#define LOM_ATTR_ARCHIVE 0x20u

typedef struct {
    int64_t size;
    int64_t mtime_ns, ctime_ns, atime_ns;
    bool is_dir;
} lom_fileinfo;

typedef struct {
    char name[260];
    lom_fileinfo info;
} lom_dirent;

typedef struct {
    uint32_t drive_type;
    uint32_t sectors_per_cluster, bytes_per_sector, free_clusters, total_clusters;
} lom_volume;

typedef struct lom_find lom_find;
typedef struct lom_regkey lom_regkey;

#define LOM_REG_ROOT_CLASSES 0x80000000u
#define LOM_REG_ROOT_USER 0x80000001u
#define LOM_REG_ROOT_MACHINE 0x80000002u
#define LOM_REG_SZ 1u
#define LOM_REG_EXPAND_SZ 2u
#define LOM_REG_BINARY 3u
#define LOM_REG_DWORD 4u

lom_file *lom_file_open(const char *path, const char *mode);
lom_file *lom_file_open_ex(const char *path, unsigned access, unsigned disposition, int *status);
int64_t lom_file_read(lom_file *f, void *buf, size_t n);
int64_t lom_file_write(lom_file *f, const void *buf, size_t n);
int64_t lom_file_seek(lom_file *f, int64_t off, int whence);
int64_t lom_file_size(lom_file *f);
int lom_file_times(lom_file *f, int64_t *mtime_ns, int64_t *ctime_ns, int64_t *atime_ns);
int lom_file_flush(lom_file *f);
int lom_file_truncate(lom_file *f);
void *lom_file_map_copy(lom_file *f, size_t *size);
void lom_file_close(lom_file *f);
int lom_file_stat(const char *path, lom_fileinfo *out);
int lom_file_mtime(const char *path, int64_t *unix_seconds);
int lom_file_order(const char *a, const char *b, int *order);
int lom_utf8_to_ansi(const char *utf8, char *out, size_t n);
int lom_ansi_to_utf8(const char *ansi, char *out, size_t n);
int lom_name_invalid(const char *path);
int lom_dir_create(const char *path);
int lom_path_remove(const char *path);
int lom_path_rename(const char *from, const char *to);
int lom_path_resolve(const char *path, char *out, size_t out_size);
void lom_path_force_fold(bool on);
int lom_files_set_layers(const char *base, const char *user);
int lom_files_layered(void);
/* fn runs when the game looks for openlom/ready.gs: the script's way to say the menu is up. */
void lom_files_on_openlom(const char *(*fn)(const char *name));
#ifdef _WIN32
void lom_on_session_end(void (*fn)(void));
#endif
int lom_files_add_layer(const char *dir);
/* Nonzero if `path`, with links resolved, lies in `root`. */
int lom_path_inside(const char *path, const char *root);
/* Nonzero for a symbolic link or junction; zero for a path that is missing. */
int lom_path_is_link(const char *path);
void lom_files_confine_reset(void);
int lom_files_confine_add(const char *root, int writable);
/* Lets a confined game write match_dir; once online is set the game stays confined until exit. */
int lom_files_confine_match(const char *match_dir, int online);
int lom_path_chdir(const char *path);
int lom_path_getcwd(char *out, size_t n);
int lom_path_resolve_mode(const char *path, const char *mode, char *out, size_t out_size);
lom_find *lom_find_open(const char *pattern, lom_dirent *first, int *err);
int lom_find_next(lom_find *f, lom_dirent *out);
void lom_find_close(lom_find *f);
int lom_temp_dir(char *out, size_t out_size);
int lom_temp_name(const char *dir, const char *prefix, uint32_t unique, char *out, size_t out_size);
int lom_module_path(char *out, size_t out_size);
int lom_volume_info(const char *root, lom_volume *out);
void lom_reg_set_store(const char *path);
lom_regkey *lom_reg_open(uint32_t root, const lom_regkey *parent, const char *subkey);
int lom_reg_query(const lom_regkey *k, const char *name, uint32_t *type, void *data, uint32_t *cb);
void lom_reg_close(lom_regkey *k);
lom_archive *lom_archive_open(const char *path);
void lom_archive_close(lom_archive *a);
lom_afile *lom_archive_file_open(lom_archive *a, const char *name);
int64_t lom_archive_file_size(lom_afile *f);
int64_t lom_archive_file_read(lom_afile *f, void *buf, size_t n);
void lom_archive_file_close(lom_afile *f);

#define LOM_SMK_HEADER_WORDS 26
#define LOM_SMK_TRACKS 7
typedef struct lom_smk lom_smk;
typedef struct {
    uint32_t width, height, frame_count;
    uint32_t usec_per_frame;
    uint32_t header[LOM_SMK_HEADER_WORDS];
    uint32_t audio_tracks;
    uint8_t channels[LOM_SMK_TRACKS], bitdepth[LOM_SMK_TRACKS];
    uint32_t rate[LOM_SMK_TRACKS];
} lom_smk_info;
lom_smk *lom_smk_open(const char *path, int *status);
lom_smk *lom_smk_open_memory(const uint8_t *data, size_t size, int *status);
void lom_smk_close(lom_smk *s);
const lom_smk_info *lom_smk_get_info(const lom_smk *s);
uint32_t lom_smk_frame(const lom_smk *s);
uint32_t lom_smk_advance_count(const lom_smk *s);
int lom_smk_next(lom_smk *s);
const uint8_t *lom_smk_pixels(const lom_smk *s);
const uint8_t *lom_smk_palette(const lom_smk *s);
int lom_smk_palette_changed(const lom_smk *s);
const uint8_t *lom_smk_audio(const lom_smk *s, unsigned track, uint32_t *bytes);
int lom_smk_blit(const lom_smk *s, uint8_t *dst, uint32_t pitch, uint32_t left, uint32_t top, uint32_t dst_height);
void lom_smk_clock_start(lom_smk *s, uint32_t now_ms);

typedef struct {
    uint32_t size, step, wpos, last_play, last_ms, ring_ms;
    uint64_t wrote, played;
    int started;
} lom_aring;
typedef struct {
    uint32_t off, n, start;
} lom_aring_span;
void lom_aring_init(lom_aring *r, uint32_t size, uint32_t step, uint32_t ring_ms);
uint32_t lom_aring_plan(lom_aring *r, uint32_t play, uint32_t write_cur, uint32_t n, uint32_t now_ms, lom_aring_span *out);
int64_t lom_aring_lead(const lom_aring *r);
int lom_smk_wait(const lom_smk *s, uint32_t now_ms);

typedef struct {
    uint32_t ord, nargs;
    int32_t ret;
    int64_t err;
    uint32_t nout;
    struct { uint32_t arg; int32_t val; } out[3];
} lom_snet_model;
const lom_snet_model *lom_snet_lookup(uint32_t ord);
uint32_t lom_snet_count(void);
const lom_snet_model *lom_snet_at(uint32_t i);
enum { LOM_DP_OK = 0, LOM_DP_UNAVAILABLE = (int32_t)0x887700fa, LOM_DP_NOTLOBBIED = (int32_t)0x8877042e, LOM_DP_BUFFERTOOSMALL = (int32_t)0x8877001e, LOM_DP_INVALIDOBJECT = (int32_t)0x88770082, LOM_DP_UNSUPPORTED = (int32_t)0x88770078 };
int32_t lom_dp_create(void);
int32_t lom_dp_enumerate_count(void);
int32_t lom_dp_lobby_create(void);
int32_t lom_dp_lobby_method(uint32_t slot);
uint32_t lom_net_calls(void);
void lom_net_note(void);
void lom_net_reset(void);

typedef struct {
    uint32_t nbuttons;
    int32_t id[3];
    const char *label[3];
    uint32_t def;
    uint32_t icon;
    int32_t esc;
} lom_dlg_plan;
enum { LOM_ICON_NONE, LOM_ICON_ERROR, LOM_ICON_QUESTION, LOM_ICON_WARNING, LOM_ICON_INFO };
void lom_dialog_plan(uint32_t type, lom_dlg_plan *p);
int32_t lom_dialog_show(const char *title, const char *text, uint32_t type);

int lom_net_available(void);

enum { LOM_LOG_DEBUG, LOM_LOG_INFO, LOM_LOG_WARN, LOM_LOG_ERROR };
void lom_log(int level, const char *fmt, ...);
void lom_set_log_level(int min_level);
void *lom_alloc(size_t bytes, bool zero);
void lom_free(void *p);
void lom_guid(uint8_t out[16]);
bool lom_point_in_ltrb(int left, int top, int right, int bottom, int x, int y);
void lom_debug_text(int x, int y, const char *s);
void lom_message_box(const char *title, const char *text);

enum { LOM_TAPE_OFF, LOM_TAPE_RECORD, LOM_TAPE_REPLAY };
enum { LOM_REC_INPUT = 1, LOM_REC_TICK = 2, LOM_REC_RAND = 3, LOM_REC_DIGEST = 4, LOM_REC_AUDIO = 5, LOM_REC_FILESIZE = 6, LOM_REC_FILETIME = 7 };

enum { LOM_EV_CLOSE = 1, LOM_EV_MOVE, LOM_EV_BUTTON, LOM_EV_KEY, LOM_EV_CHAR, LOM_EV_FOCUS, LOM_EV_EXPOSE, LOM_EV_SIZE };
typedef struct {
    uint32_t kind;
    int32_t a, b, c, d, e;
} lom_tape_input_ev;
typedef struct {
    uint64_t records, divergences, digest_ok, digest_bad, input_replayed, audio_replayed, frame_digests;
    int diverged, exhausted, mode;
    char first[160], last[160];
} lom_tape_stats;

int lom_tape_mode(void);
uint32_t lom_rand_observe(uint32_t site, uint32_t value);
int64_t lom_tape_i64(uint8_t tag, int64_t value);
void lom_state_digest(uint32_t turn, uint64_t hash);
void lom_frame_digest(uint32_t frame, uint64_t hash);
void lom_tape_input_record(const lom_tape_input_ev *ev, uint64_t frame_seq);
bool lom_tape_input_poll(uint64_t frame_seq, lom_tape_input_ev *out);
enum { LOM_TAPE_AUDIO_OPEN = 0xffffffffu };
uint32_t lom_tape_audio(uint32_t voice, uint32_t status);
void lom_tape_stats_get(lom_tape_stats *out);
uint64_t lom_frame_count(void);
/* fn runs on the drawing thread after each frame; NULL stops it. */
void lom_core_on_frame(void (*fn)(void));
/* fn is told each error a game script raises; NULL stops it. */
void lom_core_on_script_error(void (*fn)(const char *text));
void lom_core_script_error(const char *text);

#ifdef __cplusplus
}
#endif

#endif
