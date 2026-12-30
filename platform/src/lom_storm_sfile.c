#include <errno.h>
#include "lom_storm.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if !defined(LOM_NO_ZLIB) && defined(__has_include)
#if __has_include(<zlib.h>)
#include <zlib.h>
#define LOM_STORM_ZLIB 1
#endif
#endif

#define FLAG_IMPLODE 0x00000100u
#define FLAG_COMPRESS 0x00000200u
#define FLAG_ENCRYPTED 0x00010000u
#define FLAG_FIX_KEY 0x00020000u
#define FLAG_EXISTS 0x80000000u
#define KNOWN_FLAGS (FLAG_IMPLODE | FLAG_COMPRESS | FLAG_ENCRYPTED | FLAG_FIX_KEY | FLAG_EXISTS)
#define HASH_EMPTY 0xFFFFFFFFu
#define HASH_DELETED 0xFFFFFFFEu
#define MAXBITS 13
enum { MEMBER_MAX = 256 << 20 };

typedef struct {
    uint32_t name1, name2, block;
} hash_ent;

typedef struct {
    uint32_t offset, packed_size, size, flags;
} block_ent;

typedef struct {
    FILE *fp;
    unsigned long fsize;
    uint32_t sector_size, hash_count, block_count;
    hash_ent *hashes;
    block_ent *blocks;
    int priority;
    unsigned serial;
    char base[32];
} archive;

typedef struct {
    archive *a;
    uint32_t block;
    uint32_t key_name;
    uint8_t *data;
    size_t size, pos;
    int loaded, failed;
} sfile;

typedef struct {
    short count[MAXBITS + 1];
    short symbol[256];
} huff;

static uint32_t g_crypt[0x500];
static int g_crypt_ready;
static huff g_lit, g_len, g_dist;
static archive **g_arch;
static size_t g_arch_cap;
static sfile **g_file;
static size_t g_file_cap;
static unsigned g_serial;
static lom_storm_stats g_stats;
static int (*g_resolve)(const char *, char *, unsigned long);
static int (*g_resolve_only)(void);
static lom_storm_layer_fn g_layer;
static const char *(*g_swap)(const char *);

static const uint8_t LITLEN[] = {
    11, 124, 8, 7, 28, 7, 188, 13, 76, 4, 10, 8, 12, 10, 12, 10, 8, 23, 8,
    9, 7, 6, 7, 8, 7, 6, 55, 8, 23, 24, 12, 11, 7, 9, 11, 12, 6, 7, 22, 5,
    7, 24, 6, 11, 9, 6, 7, 22, 7, 11, 38, 7, 9, 8, 25, 11, 8, 11, 9, 12,
    8, 12, 5, 38, 5, 38, 5, 11, 7, 5, 6, 21, 6, 10, 53, 8, 7, 24, 10, 27,
    44, 253, 253, 253, 252, 252, 252, 13, 12, 45, 12, 45, 12, 61, 12, 45,
    44, 173};
static const uint8_t LENLEN[] = {2, 35, 36, 53, 38, 23};
static const uint8_t DISTLEN[] = {2, 20, 53, 230, 247, 151, 248};
static const int BASE[16] = {3, 2, 4, 5, 6, 7, 8, 9, 10, 12, 16, 24, 40, 72, 136, 264};
static const int EXTRA[16] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8};

static uint32_t rd32(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

static uint32_t rd16(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8;
}

static void construct(huff *h, const uint8_t *rep, size_t n)
{
    int lengths[256];
    int total = 0;
    short offs[MAXBITS + 2];
    memset(h, 0, sizeof *h);
    for (size_t i = 0; i < n; i++) {
        int len = rep[i] & 15, run = (rep[i] >> 4) + 1;
        while (run--) lengths[total++] = len;
    }
    for (int i = 0; i < total; i++) h->count[lengths[i]]++;
    memset(offs, 0, sizeof offs);
    for (int len = 1; len < MAXBITS; len++) offs[len + 1] = (short)(offs[len] + h->count[len]);
    for (int sym = 0; sym < total; sym++)
        if (lengths[sym]) h->symbol[offs[lengths[sym]]++] = (short)sym;
}

static void init_tables(void)
{
    uint32_t seed = 0x00100001;
    if (g_crypt_ready) return;
    for (uint32_t i1 = 0; i1 < 0x100; i1++) {
        uint32_t i2 = i1;
        for (int k = 0; k < 5; k++) {
            seed = (seed * 125 + 3) % 0x2AAAAB;
            uint32_t high = (seed & 0xFFFF) << 16;
            seed = (seed * 125 + 3) % 0x2AAAAB;
            g_crypt[i2] = high | (seed & 0xFFFF);
            i2 += 0x100;
        }
    }
    construct(&g_lit, LITLEN, sizeof LITLEN);
    construct(&g_len, LENLEN, sizeof LENLEN);
    construct(&g_dist, DISTLEN, sizeof DISTLEN);
    g_crypt_ready = 1;
}

static uint32_t hash_string(const char *name, int kind)
{
    uint32_t s1 = 0x7FED7FED, s2 = 0xEEEEEEEE;
    for (const unsigned char *p = (const unsigned char *)name; *p; p++) {
        uint32_t ch = *p;
        if (ch >= 'a' && ch <= 'z') ch -= 32;
        s1 = g_crypt[(uint32_t)kind * 0x100 + ch] ^ (s1 + s2);
        s2 = ch + s1 + s2 + (s2 << 5) + 3;
    }
    return s1;
}

static void decrypt(uint8_t *data, size_t len, uint32_t key)
{
    uint32_t seed = 0xEEEEEEEE;
    for (size_t i = 0; i + 4 <= len; i += 4) {
        seed += g_crypt[0x400 + (key & 0xFF)];
        uint32_t plain = rd32(data + i) ^ (key + seed);
        key = (((~key) << 0x15) + 0x11111111) | (key >> 0x0B);
        seed = plain + seed + (seed << 5) + 3;
        data[i] = (uint8_t)plain;
        data[i + 1] = (uint8_t)(plain >> 8);
        data[i + 2] = (uint8_t)(plain >> 16);
        data[i + 3] = (uint8_t)(plain >> 24);
    }
}

typedef struct {
    const uint8_t *p;
    size_t n, pos;
    uint32_t buf;
    int cnt;
} bitsrc;

static int getbits(bitsrc *s, int need, unsigned *v)
{
    while (s->cnt < need) {
        if (s->pos >= s->n) return -1;
        s->buf |= (uint32_t)s->p[s->pos++] << s->cnt;
        s->cnt += 8;
    }
    *v = s->buf & ((1u << need) - 1);
    s->buf >>= need;
    s->cnt -= need;
    return 0;
}

static int decode(bitsrc *s, const huff *h)
{
    int code = 0, first = 0, index = 0;
    for (int len = 1; len <= MAXBITS; len++) {
        unsigned bit;
        if (getbits(s, 1, &bit)) return -1;
        code |= (int)(bit ^ 1);
        int n = h->count[len];
        if (code < first + n) return h->symbol[index + code - first];
        index += n;
        first = (first + n) << 1;
        code <<= 1;
    }
    return -1;
}

static int explode(const uint8_t *in, size_t in_len, uint8_t *out, size_t expected)
{
    bitsrc s = {in, in_len, 0, 0, 0};
    unsigned lit, dict_bits, flag, extra;
    size_t n = 0;
    if (getbits(&s, 8, &lit) || lit > 1) return -1;
    if (getbits(&s, 8, &dict_bits) || dict_bits < 4 || dict_bits > 6) return -1;
    for (;;) {
        if (getbits(&s, 1, &flag)) return -1;
        if (flag) {
            int sym = decode(&s, &g_len);
            if (sym < 0 || getbits(&s, EXTRA[sym], &extra)) return -1;
            int length = BASE[sym] + (int)extra;
            if (length == 519) break;
            unsigned shift = length == 2 ? 2 : dict_bits;
            int dsym = decode(&s, &g_dist);
            unsigned low;
            if (dsym < 0 || getbits(&s, (int)shift, &low)) return -1;
            size_t dist = ((size_t)dsym << shift) + low + 1;
            if (dist > n || n + (size_t)length > expected) return -1;
            for (int i = 0; i < length; i++, n++) out[n] = out[n - dist];
        } else {
            unsigned v;
            if (n >= expected) return -1;
            if (lit) {
                int sym = decode(&s, &g_lit);
                if (sym < 0) return -1;
                v = (unsigned)sym;
            } else if (getbits(&s, 8, &v)) {
                return -1;
            }
            out[n++] = (uint8_t)v;
        }
    }
    return n == expected ? 0 : -1;
}

static int unpack_sector(const uint8_t *chunk, size_t len, uint8_t *dst, size_t want, uint32_t flags)
{
    if (len >= want) {
        memcpy(dst, chunk, want);
        g_stats.sectors_packed_stored++;
        return 0;
    }
    if (!len) return -1;
    if (flags & FLAG_IMPLODE) {
        g_stats.sectors_implode++;
        return explode(chunk, len, dst, want);
    }
    if (chunk[0] == 0x08) {
        g_stats.sectors_pkware++;
        return explode(chunk + 1, len - 1, dst, want);
    }
    if (chunk[0] == 0x02) {
        g_stats.sectors_zlib++;
#ifdef LOM_STORM_ZLIB
        uLongf got = (uLongf)want;
        if (uncompress(dst, &got, chunk + 1, (uLong)(len - 1)) != Z_OK || got != want) return -1;
        return 0;
#else
        return -1;
#endif
    }
    return -1;
}

static int load_tables(archive *a, uint32_t hash_pos, uint32_t block_pos)
{
    size_t hn = (size_t)a->hash_count * 16, bn = (size_t)a->block_count * 16;
    uint8_t *raw;
    if ((unsigned long)hash_pos + hn > a->fsize || (unsigned long)block_pos + bn > a->fsize) return -1;
    raw = malloc(hn > bn ? hn : (bn ? bn : 1));
    a->hashes = calloc(a->hash_count, sizeof *a->hashes);
    a->blocks = calloc(a->block_count ? a->block_count : 1, sizeof *a->blocks);
    if (!raw || !a->hashes || !a->blocks) {
        free(raw);
        return -1;
    }
    if (fseek(a->fp, (long)hash_pos, SEEK_SET) || fread(raw, 1, hn, a->fp) != hn) {
        free(raw);
        return -1;
    }
    decrypt(raw, hn, hash_string("(hash table)", 3));
    for (uint32_t i = 0; i < a->hash_count; i++) {
        a->hashes[i].name1 = rd32(raw + i * 16);
        a->hashes[i].name2 = rd32(raw + i * 16 + 4);
        a->hashes[i].block = rd32(raw + i * 16 + 12);
    }
    if (bn) {
        if (fseek(a->fp, (long)block_pos, SEEK_SET) || fread(raw, 1, bn, a->fp) != bn) {
            free(raw);
            return -1;
        }
        decrypt(raw, bn, hash_string("(block table)", 3));
    }
    for (uint32_t i = 0; i < a->block_count; i++) {
        a->blocks[i].offset = rd32(raw + i * 16);
        a->blocks[i].packed_size = rd32(raw + i * 16 + 4);
        a->blocks[i].size = rd32(raw + i * 16 + 8);
        a->blocks[i].flags = rd32(raw + i * 16 + 12);
    }
    free(raw);
    return 0;
}

static void archive_free(archive *a)
{
    if (!a) return;
    if (a->fp) fclose(a->fp);
    free(a->hashes);
    free(a->blocks);
    free(a);
}

#ifdef _WIN32
void lom_log_open_failed(const char *what, const char *path, const char *resolved, int status);
#endif

static archive *archive_open(const char *path)
{
    uint8_t h[32];
    archive *a = calloc(1, sizeof *a);
    if (!a) return 0;
    a->fp = fopen(path, "rb");
#ifdef _WIN32
    if (!a->fp) lom_log_open_failed("archive", path, NULL, errno);
#endif
    if (!a->fp || fseek(a->fp, 0, SEEK_END) || (long)(a->fsize = (unsigned long)ftell(a->fp)) < 0 ||
        fseek(a->fp, 0, SEEK_SET) || a->fsize < 32 || fread(h, 1, 32, a->fp) != 32 ||
        memcmp(h, "MPQ\x1a", 4) != 0 || rd16(h + 12) != 0 || rd16(h + 14) > 15) {
        archive_free(a);
        return 0;
    }
    a->sector_size = 512u << rd16(h + 14);
    a->hash_count = rd32(h + 24);
    a->block_count = rd32(h + 28);
    if (a->hash_count == 0 || (a->hash_count & (a->hash_count - 1)) || a->hash_count > (1u << 24) ||
        a->block_count > (1u << 24) || load_tables(a, rd32(h + 16), rd32(h + 20))) {
        archive_free(a);
        return 0;
    }
    a->serial = ++g_serial;
    return a;
}

static void norm_name(const char *in, char *out, size_t cap)
{
    size_t i = 0;
    for (; in[i] && i + 1 < cap; i++) out[i] = in[i] == '/' ? '\\' : in[i];
    out[i] = 0;
}

static int block_lookup(const archive *a, const char *name, uint32_t *block)
{
    uint32_t mask = a->hash_count - 1, start = hash_string(name, 0) & mask;
    uint32_t n1 = hash_string(name, 1), n2 = hash_string(name, 2);
    for (uint32_t step = 0; step < a->hash_count; step++) {
        const hash_ent *e = &a->hashes[(start + step) & mask];
        if (e->block == HASH_EMPTY) return 0;
        if (e->block != HASH_DELETED && e->name1 == n1 && e->name2 == n2) {
            *block = e->block;
            return 1;
        }
    }
    return 0;
}

static uint32_t member_key(const archive *a, const char *name, const block_ent *b)
{
    const char *base = name, *p;
    uint32_t key;
    for (p = name; *p; p++)
        if (*p == '\\' || *p == '/') base = p + 1;
    key = hash_string(base, 3);
    if (b->flags & FLAG_FIX_KEY) key = (key + b->offset) ^ b->size;
    (void)a;
    return key;
}

static int member_read(const archive *a, const block_ent *b, uint32_t key_name, uint8_t *out)
{
    uint32_t flags = b->flags, size = b->size, ss = a->sector_size, key = key_name;
    uint32_t sectors = (uint32_t)(((uint64_t)size + ss - 1) / ss);
    int enc = (flags & FLAG_ENCRYPTED) != 0, packed = (flags & (FLAG_IMPLODE | FLAG_COMPRESS)) != 0;
    uint8_t *raw = 0, *tmp = 0;
    uint32_t *bounds = 0;
    size_t done = 0;
    int rc = -1;

    if (!(flags & FLAG_EXISTS) || (flags & ~KNOWN_FLAGS)) return -1;
    if (size == 0) return 0;
    if ((unsigned long)b->offset + b->packed_size > a->fsize) return -1;
    raw = malloc(b->packed_size ? b->packed_size : 1);
    bounds = malloc(((size_t)sectors + 1) * sizeof *bounds);
    tmp = malloc(ss);
    if (!raw || !bounds || !tmp) goto done;
    if (fseek(a->fp, (long)b->offset, SEEK_SET) || fread(raw, 1, b->packed_size, a->fp) != b->packed_size) goto done;

    if (packed) {
        size_t entries = (size_t)sectors + 1;
        if (entries * 4 > b->packed_size) goto done;
        if (enc) decrypt(raw, entries * 4, key - 1);
        for (size_t i = 0; i < entries; i++) bounds[i] = rd32(raw + i * 4);
    } else {
        for (uint32_t i = 0; i <= sectors; i++) {
            uint64_t v = (uint64_t)i * ss;
            bounds[i] = v < b->packed_size ? (uint32_t)v : b->packed_size;
        }
    }

    for (uint32_t i = 0; i < sectors; i++) {
        size_t len, want = size - (size_t)i * ss < ss ? size - (size_t)i * ss : ss;
        if (bounds[i + 1] < bounds[i] || bounds[i + 1] > b->packed_size) goto done;
        len = bounds[i + 1] - bounds[i];
        if (len > ss) goto done;
        memcpy(tmp, raw + bounds[i], len);
        if (enc) {
            decrypt(tmp, len, key + i);
            g_stats.sectors_encrypted++;
        }
        if (packed) {
            if (unpack_sector(tmp, len, out + done, want, flags)) goto done;
            done += want;
        } else {
            if (len != want) goto done;
            memcpy(out + done, tmp, len);
            g_stats.sectors_plain++;
            done += len;
        }
    }
    rc = done == size ? 0 : -1;
done:
    free(raw);
    free(bounds);
    free(tmp);
    return rc;
}

static int slot_alloc(void ***tab, size_t *cap)
{
    size_t old = *cap, nc;
    void **t;
    for (size_t i = 0; i < old; i++)
        if (!(*tab)[i]) return (int)i;
    nc = old ? old * 2 : 16;
    t = realloc(*tab, nc * sizeof *t);
    if (!t) return -1;
    memset(t + old, 0, (nc - old) * sizeof *t);
    *tab = t;
    *cap = nc;
    return (int)old;
}

static archive *arch_get(int h)
{
    return h >= 1 && (size_t)h <= g_arch_cap ? g_arch[h - 1] : 0;
}

static sfile *file_get(int h)
{
    return h >= 1 && (size_t)h <= g_file_cap ? g_file[h - 1] : 0;
}

int lom_storm_SFileOpenArchive(const char *name, int priority, int flags, int *out)
{
    char path[1024], resolved[1024];
    archive *a;
    int slot;
    (void)flags;
    if (!name || !out) return 0;
    init_tables();
    norm_name(name, path, sizeof path);
#ifndef _WIN32
    for (char *p = path; *p; p++)
        if (*p == '\\') *p = '/';
#endif
    a = g_resolve_only && g_resolve_only() ? 0 : archive_open(path);
    if (!a && g_resolve && !g_resolve(name, resolved, sizeof resolved)) a = archive_open(resolved);
    if (!a) return 0;
    const char *base = path;
    for (const char *p = path; *p; p++)
        if (*p == '/' || *p == '\\') base = p + 1;
    const char *other = g_swap ? g_swap(base) : 0;
    if (other) {
        archive *b = archive_open(other);
        if (b) {
            archive_free(a);
            a = b;
        } else fprintf(stderr, "mods: cannot open %s, reading the game's own %s\n", other, base);
    }
    slot = slot_alloc((void ***)&g_arch, &g_arch_cap);
    if (slot < 0) {
        archive_free(a);
        return 0;
    }
    a->priority = priority;
    snprintf(a->base, sizeof a->base, "%.31s", base);
    g_arch[slot] = a;
    *out = slot + 1;
    return 1;
}

int lom_storm_SFileCloseArchive(int h)
{
    archive *a = arch_get(h);
    if (!a) return 0;
    for (size_t i = 0; i < g_file_cap; i++)
        if (g_file[i] && g_file[i]->a == a) lom_storm_SFileCloseFile((int)i + 1);
    archive_free(a);
    g_arch[h - 1] = 0;
    return 1;
}

static int file_load(sfile *f);

static void file_append(sfile *f, const char *tail, size_t n)
{
    uint8_t *p;
    if (file_load(f)) return;
    p = realloc(f->data, f->size + n);
    if (!p) return;
    memcpy(p + f->size, tail, n);
    f->data = p;
    f->size += n;
}

static int blank(uint8_t c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }

/* Lets a script be extended inside the dictionary it closes, which code at its end could not reach. */
static void file_close_with(sfile *f, const char *closing, size_t len)
{
    size_t n;
    if (file_load(f)) return;
    n = f->size;
    while (n && blank(f->data[n - 1])) n--;
    if (n < 4 || memcmp(f->data + n - 3, "end", 3) || !blank(f->data[n - 4])) {
        fprintf(stderr, "mods: a game script ends differently from the one openlom knows, its addition is left out\n");
        return;
    }
    f->size = n - 3;
    file_append(f, closing, len);
}

int lom_storm_SFileOpenFileEx(int h, const char *name, int scope, int *out)
{
    char nm[1024];
    archive *a = 0;
    uint32_t block = 0;
    int slot;
    sfile *f;
    lom_storm_layer layer = {0};
    int found;
    (void)scope;
    if (!name || !out) return 0;
    init_tables();
    norm_name(name, nm, sizeof nm);
    if (h) {
        a = arch_get(h);
        if (!a) return 0;
        found = block_lookup(a, nm, &block);
    } else {
        for (size_t i = 0; i < g_arch_cap; i++) {
            archive *c = g_arch[i];
            uint32_t b;
            if (!c || !block_lookup(c, nm, &b)) continue;
            if (!a || c->priority > a->priority || (c->priority == a->priority && c->serial > a->serial)) {
                a = c;
                block = b;
            }
        }
        if (!a) return 0;
        found = 1;
    }
    found = found && block < a->block_count && (a->blocks[block].flags & FLAG_EXISTS);
    if (g_layer) g_layer(a->base, nm, &layer);
    f = found || layer.data ? calloc(1, sizeof *f) : 0;
    slot = f ? slot_alloc((void ***)&g_file, &g_file_cap) : -1;
    if (slot < 0) {
        free(f);
        free(layer.data);
        free(layer.tail);
        return 0;
    }
    f->a = a;
    g_file[slot] = f;
    g_stats.files_opened++;
    if (layer.data) {
        f->data = layer.data;
        f->size = layer.size;
        f->loaded = 1;
    } else {
        uint32_t flags = a->blocks[block].flags;
        f->block = block;
        f->size = a->blocks[block].size;
        if (flags & FLAG_ENCRYPTED) {
            f->key_name = member_key(a, nm, &a->blocks[block]);
            g_stats.files_encrypted++;
        }
        if (flags & FLAG_FIX_KEY) g_stats.files_fix_key++;
    }
    if (layer.closing) file_close_with(f, layer.closing, layer.closing_len);
    if (layer.tail_len) file_append(f, layer.tail, layer.tail_len);
    free(layer.tail);
    *out = slot + 1;
    return 1;
}

static int file_load(sfile *f)
{
    if (f->loaded) return f->failed ? -1 : 0;
    f->loaded = 1;
    f->data = f->size <= MEMBER_MAX ? malloc(f->size ? f->size : 1) : 0;
    if (!f->data || member_read(f->a, &f->a->blocks[f->block], f->key_name, f->data)) {
        fprintf(stderr, "files: a member of %zu bytes in %s cannot be read\n", f->size, f->a->base);
        free(f->data);
        f->data = 0;
        f->failed = 1;
        return -1;
    }
    return 0;
}

int lom_storm_SFileGetFileSize(int h, int *size_high)
{
    sfile *f = file_get(h);
    if (!f || f->size > MEMBER_MAX) return -1;
    if (size_high) *size_high = 0;
    return (int)(uint32_t)f->size;
}

int lom_storm_SFileReadFile(int h, void *buf, int bytes, int *bytes_read, int overlapped)
{
    sfile *f = file_get(h);
    size_t n;
    (void)overlapped;
    if (bytes_read) *bytes_read = 0;
    if (!f || !buf || bytes < 0) return 0;
    if (file_load(f)) return 0;
    n = f->size - f->pos;
    if ((size_t)bytes < n) n = (size_t)bytes;
    memcpy(buf, f->data + f->pos, n);
    f->pos += n;
    if (bytes_read) *bytes_read = (int)n;
    return n == (size_t)bytes;
}

int lom_storm_SFileSetFilePointer(int h, int dist_low, int *dist_high, int method)
{
    sfile *f = file_get(h);
    int64_t d, base, target;
    if (!f || method < 0 || method > 2) return -1;
    d = dist_high ? (int64_t)(((uint64_t)(uint32_t)*dist_high << 32) | (uint32_t)dist_low) : (int64_t)dist_low;
    base = method == 1 ? (int64_t)f->pos : method == 2 ? (int64_t)f->size : 0;
    target = base + d;
    if (target < 0) return -1;
    if ((uint64_t)target > f->size) target = (int64_t)f->size;
    f->pos = (size_t)target;
    if (dist_high) *dist_high = 0;
    return (int)(uint32_t)f->pos;
}

int lom_storm_SFileCloseFile(int h)
{
    sfile *f = file_get(h);
    if (!f) return 0;
    free(f->data);
    free(f);
    g_file[h - 1] = 0;
    return 1;
}

void lom_storm_set_path_resolver(int (*resolve)(const char *path, char *out, unsigned long out_size))
{
    g_resolve = resolve;
}

void lom_storm_set_resolve_only(int (*only)(void))
{
    g_resolve_only = only;
}

void lom_storm_set_layer(lom_storm_layer_fn layer)
{
    g_layer = layer;
}

void lom_storm_set_swap(const char *(*swap)(const char *name))
{
    g_swap = swap;
}

struct lom_storm_pack {
    archive *a;
};


lom_storm_pack *lom_storm_pack_open(const char *path)
{
    lom_storm_pack *pack = calloc(1, sizeof *pack);
    init_tables();
    if (pack && !(pack->a = archive_open(path))) {
        free(pack);
        return 0;
    }
    return pack;
}

static const block_ent *pack_find(const lom_storm_pack *pack, const char *member, char *name, size_t cap)
{
    uint32_t block;
    norm_name(member, name, cap);
    if (!pack || !block_lookup(pack->a, name, &block) || block >= pack->a->block_count ||
        !(pack->a->blocks[block].flags & FLAG_EXISTS))
        return 0;
    return &pack->a->blocks[block];
}

int lom_storm_pack_has(const lom_storm_pack *pack, const char *member)
{
    char name[1024];
    return pack_find(pack, member, name, sizeof name) != 0;
}

uint8_t *lom_storm_pack_read(const lom_storm_pack *pack, const char *member, size_t *len)
{
    char name[1024];
    const block_ent *b = pack_find(pack, member, name, sizeof name);
    uint8_t *data = b && b->size <= MEMBER_MAX ? malloc(b->size ? b->size : 1) : 0;
    if (!data) return 0;
    if (!b->size) {
        if (len) *len = 0;
        return data;
    }
    uint32_t key = b->flags & FLAG_ENCRYPTED ? member_key(pack->a, name, b) : 0;
    if (member_read(pack->a, b, key, data)) {
        free(data);
        return 0;
    }
    *len = b->size;
    return data;
}

uint8_t *lom_storm_pack_stored(const lom_storm_pack *pack, uint32_t name1, uint32_t name2, uint32_t shift, size_t *packed,
                               uint32_t *size, uint32_t *flags)
{
    const archive *a = pack ? pack->a : 0;
    if (!a || (shift != LOM_STORM_ANY_SHIFT && a->sector_size != 512u << shift)) return 0;
    for (uint32_t i = 0; i < a->hash_count; i++) {
        const hash_ent *e = &a->hashes[i];
        if (e->block >= a->block_count || e->name1 != name1 || e->name2 != name2) continue;
        const block_ent *b = &a->blocks[e->block];
        if (!(b->flags & FLAG_EXISTS) || b->offset > a->fsize || b->packed_size > a->fsize - b->offset) return 0;
        uint8_t *data = malloc(b->packed_size ? b->packed_size : 1);
        if (!data || fseek(a->fp, (long)b->offset, SEEK_SET) || fread(data, 1, b->packed_size, a->fp) != b->packed_size) {
            free(data);
            return 0;
        }
        *packed = b->packed_size;
        *size = b->size;
        *flags = b->flags;
        return data;
    }
    return 0;
}

void lom_storm_pack_close(lom_storm_pack *pack)
{
    if (!pack) return;
    archive_free(pack->a);
    free(pack);
}

void lom_storm_stats_get(lom_storm_stats *out, int reset)
{
    if (out) *out = g_stats;
    if (reset) memset(&g_stats, 0, sizeof g_stats);
}
