#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "lom_platform.h"
#include "lom_native.h"
#include "com_internal.h"

static uint16_t g_shown[640 * 480];
static int g_traced;

static void stale_trace(const char *name)
{
    int pitch = lom_surface_pitch(lom_com_frame);
    const uint8_t *p = lom_surface_pixels(lom_com_frame);
    unsigned stale = 0;
    int x0 = 640, y0 = 480, x1 = 0, y1 = 0;
    for (int y = 0; y < 480; y++) {
        const uint16_t *r = (const uint16_t *)(p + (size_t)y * (size_t)pitch);
        for (int x = 0; x < 640; x++) {
            if (r[x] == g_shown[y * 640 + x]) continue;
            stale++;
            if (x < x0) x0 = x;
            if (x > x1) x1 = x;
            if (y < y0) y0 = y;
            if (y > y1) y1 = y;
        }
    }
    fprintf(stderr, "shot %s stale %u dirty %d age %u box %d %d %d %d\n", name, stale, lom_com_dirty,
            (unsigned)((uint32_t)lom_ticks_peek() - lom_com_last_present), x0, y0, x1, y1);
}

void lom_com_present_trace(const char *site)
{
    static uint16_t b[640 * 480];
    static unsigned n;
    int pitch = lom_surface_pitch(lom_com_frame);
    const uint8_t *p = lom_surface_pixels(lom_com_frame);
    unsigned changed = 0, revert = 0;
    int x0 = 640, y0 = 480, x1 = 0, y1 = 0;
    for (int y = 0; y < 480; y++) {
        const uint16_t *r = (const uint16_t *)(p + (size_t)y * (size_t)pitch);
        for (int x = 0; x < 640; x++) {
            int i = y * 640 + x;
            if (r[x] != g_shown[i]) {
                changed++;
                if (r[x] == b[i]) {
                    revert++;
                    if (x < x0) x0 = x;
                    if (x > x1) x1 = x;
                    if (y < y0) y0 = y;
                    if (y > y1) y1 = y;
                }
            }
            b[i] = g_shown[i];
            g_shown[i] = r[x];
        }
    }
    g_traced = 1;
    fprintf(stderr, "present %u %u %s changed %u revert %u box %d %d %d %d\n", ++n, (unsigned)lom_ticks_peek(), site, changed, revert, x0, y0, x1, y1);
}

static uint32_t crc_tab[256];

static uint32_t crc32_buf(uint32_t c, const uint8_t *b, size_t n)
{
    if (!crc_tab[1])
        for (uint32_t i = 0; i < 256; i++) {
            uint32_t v = i;
            for (int k = 0; k < 8; k++) v = (v & 1) ? 0xedb88320u ^ (v >> 1) : v >> 1;
            crc_tab[i] = v;
        }
    c = ~c;
    while (n--) c = crc_tab[(c ^ *b++) & 255] ^ (c >> 8);
    return ~c;
}

static void put32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}

static void png_chunk(FILE *f, const char *type, const uint8_t *d, uint32_t n)
{
    uint8_t h[8];
    put32(h, n);
    memcpy(h + 4, type, 4);
    fwrite(h, 1, 8, f);
    if (n) fwrite(d, 1, n, f);
    uint32_t c = crc32_buf(0, (const uint8_t *)type, 4);
    if (n) c = crc32_buf(c, d, n);
    uint8_t t[4];
    put32(t, c);
    fwrite(t, 1, 4, f);
}

static int write_png_rgb(const char *path, const uint8_t *rgb, int w, int h)
{
    size_t row = (size_t)w * 3 + 1, raw = row * (size_t)h;
    uint8_t *z = malloc(raw + (raw / 65535 + 2) * 5 + 8);
    uint8_t *im = malloc(raw);
    if (!z || !im) {
        free(z);
        free(im);
        return -1;
    }
    for (int y = 0; y < h; y++) {
        im[(size_t)y * row] = 0;
        memcpy(im + (size_t)y * row + 1, rgb + (size_t)y * (size_t)w * 3, (size_t)w * 3);
    }
    size_t zn = 0;
    z[zn++] = 0x78;
    z[zn++] = 1;
    uint32_t a = 1, b = 0;
    for (size_t i = 0; i < raw; i++) {
        a = (a + im[i]) % 65521;
        b = (b + a) % 65521;
    }
    for (size_t off = 0; off < raw;) {
        size_t n = raw - off > 65535 ? 65535 : raw - off;
        z[zn++] = off + n == raw;
        z[zn++] = (uint8_t)n;
        z[zn++] = (uint8_t)(n >> 8);
        z[zn++] = (uint8_t)~n;
        z[zn++] = (uint8_t)(~n >> 8);
        memcpy(z + zn, im + off, n);
        zn += n;
        off += n;
    }
    put32(z + zn, (b << 16) | a);
    zn += 4;
    FILE *f = fopen(path, "wb");
    if (!f) {
        free(z);
        free(im);
        return -1;
    }
    static const uint8_t sig[8] = {0x89, 'P', 'N', 'G', 13, 10, 26, 10};
    fwrite(sig, 1, 8, f);
    uint8_t ih[13];
    put32(ih, (uint32_t)w);
    put32(ih + 4, (uint32_t)h);
    ih[8] = 8;
    ih[9] = 2;
    ih[10] = ih[11] = ih[12] = 0;
    png_chunk(f, "IHDR", ih, 13);
    png_chunk(f, "IDAT", z, (uint32_t)zn);
    png_chunk(f, "IEND", NULL, 0);
    fclose(f);
    free(z);
    free(im);
    return 0;
}

static const char *g_shot_name;

static void dump_frame(const char *tag)
{
    const char *dir = getenv("LOM_DUMP_FRAMES");
    if (!dir || !dir[0] || !lom_com_frame) return;
    const char *pre = getenv("LOM_DUMP_PREFIX");
    char path[1024];
    if (g_shot_name)
        snprintf(path, sizeof path, "%s/%s.png", dir, g_shot_name);
    else
        snprintf(path, sizeof path, "%s/%s-%s.png", dir, pre && pre[0] ? pre : "frame", tag);
    int w, h;
    lom_surface_size(lom_com_frame, &w, &h);
    if (lom_surface_format(lom_com_frame) != LOM_PIX_RGB565) {
        fprintf(stderr, "frame dump %s: skipped, frame format %d is not RGB565\n", tag, (int)lom_surface_format(lom_com_frame));
        return;
    }
    const uint8_t *p = lom_surface_pixels(lom_com_frame);
    int pitch = lom_surface_pitch(lom_com_frame);
    uint8_t *rgb = malloc((size_t)w * (size_t)h * 3);
    unsigned char *seen = calloc(65536 / 8, 1);
    if (!rgb || !seen) {
        free(rgb);
        free(seen);
        return;
    }
    const uint32_t rm = 0xf800, gm = 0x07e0, bm = 0x001f;
    size_t nonblack = 0, distinct = 0;
    for (int y = 0; y < h; y++) {
        const uint16_t *r = (const uint16_t *)(p + (size_t)y * (size_t)pitch);
        for (int x = 0; x < w; x++) {
            uint32_t v = r[x];
            uint32_t rr = (v & rm) >> 11, gg = (v & gm) >> 5, bb = v & bm;
            uint8_t *o = rgb + ((size_t)y * (size_t)w + (size_t)x) * 3;
            o[0] = (uint8_t)((rr << 3) | (rr >> 2));
            o[1] = (uint8_t)((gg << 2) | (gg >> 4));
            o[2] = (uint8_t)((bb << 3) | (bb >> 2));
            if (v) nonblack++;
            if (!(seen[v >> 3] & (1u << (v & 7)))) {
                seen[v >> 3] |= (unsigned char)(1u << (v & 7));
                distinct++;
            }
        }
    }
    int rc = write_png_rgb(path, rgb, w, h);
    fprintf(stderr, "frame dump %s: %s rc=%d %dx%d nonblack %.2f%% (%zu of %zu) distinct colours %zu\n", tag, path, rc, w, h,
            100.0 * (double)nonblack / ((double)w * (double)h), nonblack, (size_t)w * (size_t)h, distinct);
    free(rgb);
    free(seen);
}

static int g_dump_first, g_dump_last_done;
static unsigned long g_flips;
static double g_flip_t0;
static int g_dump_seq;

static double mono_now(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
}

static void dump_last(void)
{
    if (g_dump_last_done) return;
    g_dump_last_done = 1;
    dump_frame("last");
    double dt = g_flips ? mono_now() - g_flip_t0 : 0;
    fprintf(stderr, "frame stats: flips %lu in %.1fs (%.1f/s), distinct dumped %d\n", g_flips, dt, dt > 0 ? (double)g_flips / dt : 0.0, g_dump_seq);
    fflush(stderr);
}

static void on_term(int sig)
{
    (void)sig;
    if (g_dump_first) dump_last();
    _exit(143);
}

void lom_native_shot(const char *name)
{
    g_shot_name = name;
    if (g_traced) stale_trace(name);
    dump_frame("shot");
    g_shot_name = 0;
}

void lom_dump_frames_crash(void) { if (g_dump_first) dump_last(); }

static uint64_t g_dump_hash;

static void dump_distinct(void)
{
    if (!lom_com_frame || !getenv("LOM_DUMP_FRAMES")) return;
    const char *mx = getenv("LOM_DUMP_MAX");
    if (g_dump_seq >= (mx && mx[0] ? atoi(mx) : 20)) return;
    if (lom_surface_format(lom_com_frame) != LOM_PIX_RGB565) return;
    int w, h;
    lom_surface_size(lom_com_frame, &w, &h);
    const uint8_t *p = lom_surface_pixels(lom_com_frame);
    int pitch = lom_surface_pitch(lom_com_frame);
    uint64_t hv = 1469598103934665603ull;
    for (int y = 0; y < h; y++) {
        const uint8_t *r = p + (size_t)y * (size_t)pitch;
        for (int x = 0; x < w * 2; x += 2) {
            hv ^= (uint64_t)r[x] | ((uint64_t)r[x + 1] << 8);
            hv *= 1099511628211ull;
        }
    }
    if (hv == g_dump_hash && g_dump_seq > 0) return;
    g_dump_hash = hv;
    char tag[16];
    snprintf(tag, sizeof tag, "f%02d", g_dump_seq++);
    dump_frame(tag);
}

void lom_com_dump_written(void)
{
    if (!g_dump_first && lom_com_frame && getenv("LOM_DUMP_FRAMES")) {
        g_dump_first = 1;
        g_flip_t0 = mono_now();
        dump_frame("first");
        atexit(dump_last);
        signal(SIGTERM, on_term);
    }
    g_flips++;
    dump_distinct();
}
