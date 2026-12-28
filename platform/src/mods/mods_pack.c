#include "mods_pack.h"
#include "lom_storm.h"
#include "mods_sha256.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zstd.h>
#ifdef LOM_XP
#include <fcntl.h>
#include <io.h>
#include <sys/stat.h>
#endif

/* The recipe format is described in tools/lompack.py. */
enum { HEAD_N = 32, ENTRY_N = 61, NAME_N = 260, SLOTS = 1 << 16, VERSION = 1, SHIFT_MAX = 8 };
enum { FROM_SOURCE, FROM_DELTA, PLAYER_STORED, DELTA_STORED };
static const uint32_t EMPTY = 0xFFFFFFFFu, DELETED = 0xFFFFFFFEu;
static const uint32_t EXISTS = 0x80000000u, FIX_KEY = 0x00020000u;
static const uint64_t BASE_MAX = 512u << 20, TARGET_MAX = 512u << 20, OUT_MAX = 1u << 30;

typedef struct {
    const uint8_t *p;
    size_t left;
    int bad;
} reader;

static const uint8_t *take(reader *r, size_t n)
{
    if (r->bad || n > r->left) {
        r->bad = 1;
        return NULL;
    }
    const uint8_t *p = r->p;
    r->p += n;
    r->left -= n;
    return p;
}

static uint32_t le32(const uint8_t *p) { return p ? p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24 : 0; }
static uint16_t le16(const uint8_t *p) { return p ? (uint16_t)(p[0] | p[1] << 8) : 0; }

static void put32(uint8_t *p, uint32_t v)
{
    for (int i = 0; i < 4; i++) p[i] = (uint8_t)(v >> 8 * i);
}

/* The MPQ format's own scrambling of its two tables. */
static void table_encrypt(uint8_t *data, size_t n, const char *name)
{
    uint32_t crypt[0x500], seed = 0x00100001, a = 0x7FED7FED, b = 0xEEEEEEEE;
    for (int i = 0; i < 256; i++)
        for (int k = 0, j = i; k < 5; k++, j += 256) {
            seed = (seed * 125 + 3) % 0x2AAAAB;
            uint32_t high = (seed & 0xFFFF) << 16;
            seed = (seed * 125 + 3) % 0x2AAAAB;
            crypt[j] = high | (seed & 0xFFFF);
        }
    for (; *name; name++) {
        uint32_t c = (uint32_t)(*name >= 'a' && *name <= 'z' ? *name - 32 : *name);
        a = crypt[0x300 + c] ^ (a + b);
        b = c + a + b + (b << 5) + 3;
    }
    seed = 0xEEEEEEEE;
    for (size_t i = 0; i + 4 <= n; i += 4) {
        uint32_t plain = le32(data + i);
        seed += crypt[0x400 + (a & 0xFF)];
        put32(data + i, plain ^ (a + seed));
        a = ((~a << 21) + 0x11111111) | (a >> 11);
        seed = plain + seed + (seed << 5) + 3;
    }
}

static int digest_is(const uint8_t *data, size_t n, const uint8_t *want)
{
    lom_sha256 s;
    uint8_t got[32];
    lom_sha256_init(&s);
    lom_sha256_add(&s, data, n);
    lom_sha256_end(&s, got);
    return !memcmp(got, want, sizeof got);
}

static int refuse(char *why, size_t n, const char *what)
{
    snprintf(why, n, "%s", what);
    return 0;
}

typedef struct {
    uint32_t at, size;
} span;

typedef struct {
    uint32_t sector_shift, slots, entries, sources, base_size, target_size;
    const uint8_t *entry, *slot;
    uint8_t *base, *target;
    span *source;
    lom_storm_pack *pack;
} job;

/* Every source member, joined: what the delta was made against. */
static int gather(job *j, reader *r, char *why, size_t n)
{
    uint32_t filled = 0, differ = 0;
    j->source = calloc(j->sources ? j->sources : 1, sizeof *j->source);
    j->base = malloc(j->base_size ? j->base_size : 1);
    if (!j->source || !j->base) return refuse(why, n, "Not enough memory");
    for (uint32_t i = 0; i < j->sources; i++) {
        char name[NAME_N];
        uint16_t len = le16(take(r, 2));
        const uint8_t *raw = len < NAME_N ? take(r, len) : NULL;
        const uint8_t *size_at = take(r, 4), *digest = take(r, 32);
        if (!raw || !digest || le32(size_at) > j->base_size - filled) return refuse(why, n, "Its recipe is damaged");
        memcpy(name, raw, len);
        name[len] = 0;
        uint32_t size = le32(size_at);
        size_t got = 0;
        uint8_t *data = lom_storm_pack_read(j->pack, name, &got);
        if (data && got == size && digest_is(data, got, digest)) memcpy(j->base + filled, data, got);
        else differ++;
        free(data);
        j->source[i] = (span){filled, size};
        filled += size;
    }
    if (differ) {
        snprintf(why, n, "It needs the files of Lords of Magic Special Edition. %u files of yours are different",
                 (unsigned)differ);
        return 0;
    }
    return filled == j->base_size || refuse(why, n, "Its recipe is damaged");
}

static int unpack(job *j, const uint8_t *zst, size_t zst_len, char *why, size_t n)
{
    j->target = malloc(j->target_size ? j->target_size : 1);
    ZSTD_DCtx *d = ZSTD_createDCtx();
    int ok = d && j->target && !ZSTD_isError(ZSTD_DCtx_setParameter(d, ZSTD_d_windowLogMax, 30)) &&
             !ZSTD_isError(ZSTD_DCtx_refPrefix(d, j->base, j->base_size));
    size_t got = ok ? ZSTD_decompressDCtx(d, j->target, j->target_size, zst, zst_len) : 0;
    ZSTD_freeDCtx(d);
    return (ok && !ZSTD_isError(got) && got == j->target_size) || refuse(why, n, "Its changes cannot be unpacked. The package is damaged");
}

/* One entry's bytes as they go into the archive, its flags and its unpacked size. */
static const uint8_t *entry_bytes(job *j, const uint8_t *e, uint8_t **owned, uint32_t *packed, uint32_t *flags, uint32_t *size)
{
    uint32_t name1 = le32(e + 1), name2 = le32(e + 5), at = le32(e + 17), want = le32(e + 21), stored = le32(e + 25);
    const uint8_t *data = NULL;
    *owned = NULL;
    *flags = EXISTS;
    *size = want;
    *packed = want;
    if (e[0] == FROM_SOURCE) {
        if (at < j->sources && j->source[at].size == want) data = j->base + j->source[at].at;
    } else if (e[0] == FROM_DELTA) {
        if (at <= j->target_size && want <= j->target_size - at) data = j->target + at;
    } else if (e[0] == PLAYER_STORED) {
        size_t len = 0;
        uint32_t raw_size = 0, raw_flags = 0;
        *owned = lom_storm_pack_stored(j->pack, name1, name2, j->sector_shift, &len, &raw_size, &raw_flags);
        if (*owned && len <= OUT_MAX && raw_size == want && raw_flags == le32(e + 13) && (raw_flags & (EXISTS | FIX_KEY)) == EXISTS) {
            data = *owned;
            *packed = (uint32_t)len;
            *flags = raw_flags;
        }
    } else if (e[0] == DELTA_STORED) {
        *flags = le32(e + 13);
        *packed = stored;
        if (at <= j->target_size && stored <= j->target_size - at && (*flags & (EXISTS | FIX_KEY)) == EXISTS) data = j->target + at;
    }
    return data && digest_is(data, *packed, e + 29) ? data : NULL;
}

static int write_at(FILE *f, uint32_t at, const void *data, size_t n)
{
    return !fseek(f, (long)at, SEEK_SET) && fwrite(data, 1, n, f) == n;
}

static int write_archive(job *j, FILE *f, char *why, size_t n)
{
    uint8_t *blocks = calloc(j->entries ? j->entries : 1, 16), *hashes = malloc((size_t)j->slots * 16), head[HEAD_N] = {0};
    uint64_t end = HEAD_N;
    int ok = blocks && hashes;
    if (!ok) refuse(why, n, "Not enough memory");
    for (uint32_t i = 0; ok && i < j->entries; i++) {
        uint8_t *owned;
        uint32_t packed, flags, size;
        const uint8_t *data = entry_bytes(j, j->entry + (size_t)i * ENTRY_N, &owned, &packed, &flags, &size);
        if (!data || end + packed > OUT_MAX) ok = refuse(why, n, "An entry does not match its recipe");
        else if (!write_at(f, (uint32_t)end, data, packed)) ok = refuse(why, n, "Cannot write it. Is the disk full?");
        put32(blocks + (size_t)i * 16, (uint32_t)end);
        put32(blocks + (size_t)i * 16 + 4, ok ? packed : 0);
        put32(blocks + (size_t)i * 16 + 8, ok ? size : 0);
        put32(blocks + (size_t)i * 16 + 12, ok ? flags : 0);
        end += ok ? packed : 0;
        free(owned);
    }
    for (uint32_t i = 0; ok && i < j->slots; i++) {
        uint8_t *h = hashes + (size_t)i * 16;
        uint32_t number = le32(j->slot + (size_t)i * 4);
        memset(h, 0xFF, 16);
        if (number == DELETED) put32(h + 12, DELETED);
        else if (number != EMPTY) {
            if (number >= j->entries) {
                ok = refuse(why, n, "Its recipe is damaged");
                break;
            }
            const uint8_t *e = j->entry + (size_t)number * ENTRY_N;
            memcpy(h, e + 1, 8);
            memcpy(h + 8, e + 9, 4);
            put32(h + 12, number);
        }
    }
    if (ok) {
        uint32_t hash_at = (uint32_t)end, block_at = hash_at + j->slots * 16;
        table_encrypt(hashes, (size_t)j->slots * 16, "(hash table)");
        table_encrypt(blocks, (size_t)j->entries * 16, "(block table)");
        memcpy(head, "MPQ\x1a", 4);
        put32(head + 4, HEAD_N);
        put32(head + 8, block_at + j->entries * 16);
        put32(head + 12, j->sector_shift << 16);
        put32(head + 16, hash_at);
        put32(head + 20, block_at);
        put32(head + 24, j->slots);
        put32(head + 28, j->entries);
        ok = write_at(f, hash_at, hashes, (size_t)j->slots * 16) && write_at(f, block_at, blocks, (size_t)j->entries * 16) &&
             write_at(f, 0, head, HEAD_N);
        if (!ok) refuse(why, n, "Cannot write it. Is the disk full?");
    }
    free(blocks);
    free(hashes);
    return ok;
}

/* The finished file is read again, so a bad disk cannot leave a mod that differs from the recipe. */
static int read_back(const job *j, const char *path, char *why, size_t n)
{
    FILE *f = fopen(path, "rb");
    uint8_t head[HEAD_N], *blocks = malloc(j->entries ? (size_t)j->entries * 16 : 1);
    int ok = f && blocks && fread(head, 1, HEAD_N, f) == HEAD_N;
    uint64_t at = HEAD_N;
    for (uint32_t i = 0; ok && i < j->entries; i++) {
        const uint8_t *e = j->entry + (size_t)i * ENTRY_N;
        uint32_t len = le32(e + 25);
        uint8_t *data = malloc(len ? len : 1);
        ok = data && !fseek(f, (long)at, SEEK_SET) && fread(data, 1, len, f) == len && digest_is(data, len, e + 29);
        free(data);
        at += len;
    }
    if (f) fclose(f);
    free(blocks);
    return ok || refuse(why, n, "What was written does not read back correctly");
}

int lom_mods_pack_archive(const char *original, const uint8_t *recipe, size_t recipe_len, const uint8_t *zst, size_t zst_len,
                          const char *out, char *why, size_t n)
{
    reader r = {recipe, recipe_len, 0};
    const uint8_t *head = take(&r, HEAD_N);
    job j = {0};
    if (!head || memcmp(head, "LOMR", 4) || le32(head + 4) != VERSION) return refuse(why, n, "Its recipe is not one this version reads");
    j.sector_shift = le32(head + 8);
    j.slots = le32(head + 12);
    j.entries = le32(head + 16);
    j.sources = le32(head + 20);
    j.base_size = le32(head + 24);
    j.target_size = le32(head + 28);
    if (j.sector_shift > SHIFT_MAX || !j.slots || j.slots > SLOTS || (j.slots & (j.slots - 1)) || j.entries > j.slots ||
        j.sources > SLOTS || j.base_size > BASE_MAX || j.target_size > TARGET_MAX)
        return refuse(why, n, "Its recipe is damaged");
    if (!(j.pack = lom_storm_pack_open(original))) return refuse(why, n, "Your game's archive cannot be read");
    int ok = gather(&j, &r, why, n);
    if (ok) {
        j.entry = take(&r, (size_t)j.entries * ENTRY_N);
        j.slot = take(&r, (size_t)j.slots * 4);
        if (r.bad || r.left) ok = refuse(why, n, "Its recipe is damaged");
    }
    ok = ok && unpack(&j, zst, zst_len, why, n);
    if (ok) {
#ifdef LOM_XP
        int fd = _open(out, _O_WRONLY | _O_CREAT | _O_EXCL | _O_BINARY, _S_IREAD | _S_IWRITE);
        FILE *f = fd < 0 ? NULL : _fdopen(fd, "wb");
#else
        FILE *f = fopen(out, "wbx");
#endif
        if (!f) ok = refuse(why, n, "Cannot write it");
        else {
            ok = write_archive(&j, f, why, n);
            if (fclose(f) && ok) ok = refuse(why, n, "Cannot write it. Is the disk full?");
            ok = ok && read_back(&j, out, why, n);
            if (!ok) remove(out);
        }
    }
    lom_storm_pack_close(j.pack);
    free(j.source);
    free(j.base);
    free(j.target);
    return ok;
}
