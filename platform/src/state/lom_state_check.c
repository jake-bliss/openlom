#include "lom_state_check.h"

#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    FILE_MAX = 32 << 20,
    SPRITES_MAX = 1 << 17,
    NAME_MAX_LEN = 0xc8,
    ALARM_ARGS = 10,
    ARMY_UNITS = 15,
    HEAP_MAX = 256 << 20,
};

typedef struct {
    const uint8_t *p;
    size_t n, at;
    const lom_state_env *env;
    lom_state_report *r;
    size_t heap, reads_cap;
    int version, keep, new_names, cells;
    const char *section;
    char **added;
    jmp_buf out;
} state;

static void say(state *s, const char *kind, const char *fmt, va_list ap)
{
    char text[128];
    vsnprintf(text, sizeof text, fmt, ap);
    snprintf(s->r->why, sizeof s->r->why, "%s%s%s at byte %zu", s->section, *s->section ? ": " : "", text, s->at);
    if (s->env->note) {
        char line[200];
        snprintf(line, sizeof line, "%s: %s", kind, s->r->why);
        s->env->note(s->env->ctx, line);
    }
}

static void bad(state *s, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    say(s, "refused", fmt, ap);
    va_end(ap);
    longjmp(s->out, 1);
}

static void odd(state *s, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    s->r->warnings++;
    if (s->r->warnings <= 20 || s->env->strict)
        say(s, s->env->strict ? "refused" : "noted", fmt, ap);
    va_end(ap);
    if (s->env->strict)
        longjmp(s->out, 1);
}

static const uint8_t *take(state *s, size_t len)
{
    const uint8_t *p = s->p + s->at;
    if (len > s->n - s->at)
        bad(s, "ends early");
    s->at += len;
    if (s->keep && len) {
        if (s->r->nreads == s->reads_cap) {
            size_t cap = s->reads_cap ? s->reads_cap * 2 : 4096;
            size_t *v = realloc(s->r->reads, cap * sizeof *v);
            if (!v)
                bad(s, "out of memory");
            s->r->reads = v;
            s->reads_cap = cap;
        }
        s->r->reads[s->r->nreads++] = s->at;
    }
    return p;
}

static void skip(state *s, int count, size_t len)
{
    while (count-- > 0)
        take(s, len);
}

static void words(state *s, int count) { skip(s, count, 4); }

static int word(state *s)
{
    const uint8_t *p = take(s, 4);
    return (int)((uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24);
}

static int within(state *s, int v, int lo, int hi, const char *what)
{
    if (v < lo || v > hi)
        bad(s, "%s %d is out of range", what, v);
    return v;
}

static int count(state *s, const char *what, int max) { return within(s, word(s), 0, max, what); }

static void fits(state *s, int n, size_t least, const char *what)
{
    if (n > 0 && (size_t)n > (s->n - s->at) / least)
        bad(s, "%s %d is more than the file holds", what, n);
}

static int records(state *s, const char *what, size_t least)
{
    int n = word(s);
    if (n < 0)
        bad(s, "%s %d is out of range", what, n);
    fits(s, n, least, what);
    return n;
}

static void grid(state *s, int w, int h, size_t cell, const char *what)
{
    uint64_t cells = (uint64_t)w * (uint64_t)h;
    if (cells > INT32_MAX || cells > (s->n - s->at) / cell)
        bad(s, "%s is larger than the file holds", what);
}

static void heap(state *s, size_t bytes)
{
    s->heap += bytes;
    if (s->env->strict && s->heap > HEAP_MAX)
        bad(s, "asks for too much memory");
}

static void ended(state *s, const uint8_t *text, size_t len, const char *what)
{
    if (len && !memchr(text, 0, len))
        bad(s, "%s has no end", what);
}

static int newly_named(state *s, const char *name)
{
    for (int i = 0; i < s->new_names; i++)
        if (!strcmp(s->added[i], name))
            return s->new_names;
    char **v = realloc(s->added, (size_t)(s->new_names + 1) * sizeof *v);
    if (!v)
        bad(s, "out of memory");
    s->added = v;
    if (!(s->added[s->new_names] = strdup(name)))
        bad(s, "out of memory");
    return ++s->new_names;
}

static int left_over(const char *name, int len, int kind)
{
    static const char known[] = "remove_buff_by_turn";
    return len == (int)sizeof known - 1 && !memcmp(name, known, sizeof known - 1)
           && (kind == LOM_NAME_UNKNOWN || kind == LOM_NAME_UNDEFINED || kind == LOM_NAME_DATA);
}

static void script_name(state *s)
{
    char name[NAME_MAX_LEN];
    int len = within(s, word(s), 1, NAME_MAX_LEN - 1, "script name length");
    memcpy(name, take(s, (size_t)len), (size_t)len);
    name[len] = 0;
    int kind = s->env->name_kind ? s->env->name_kind(s->env->ctx, name) : LOM_NAME_SAFE;
    if (kind == LOM_NAME_UNKNOWN && newly_named(s, name) > s->env->name_room)
        bad(s, "too many new script names");
    if (left_over(name, len, kind))
        return;
    if (kind == LOM_NAME_UNKNOWN || kind == LOM_NAME_UNDEFINED)
        odd(s, "script %.60s is not in this game", name);
    else if (kind == LOM_NAME_HARMFUL)
        odd(s, "script %.60s can save, delete or quit", name);
    else if (kind != LOM_NAME_SAFE)
        odd(s, "%.60s is not a game script", name);
}

static void arguments(state *s) { words(s, count(s, "alarm argument count", ALARM_ARGS)); }

static void sprite_head(state *s, int cls)
{
    int class_id = word(s), location = word(s);
    words(s, 2);
    int id = word(s);
    words(s, 1);
    if (class_id != cls)
        bad(s, "sprite class %d inside a class %d record", class_id, cls);
    if (location < 0 || location >= s->cells) {
        if (cls == 0)
            bad(s, "army location %d is off the map", location);
        if (location != -1)
            odd(s, "location %d is off the map", location);
    }
    if (id < -1 || id >= SPRITES_MAX)
        odd(s, "sprite id %d", id);
}

static void effect(state *s)
{
    words(s, 4);
    if (s->version >= 0x43)
        words(s, 2);
    if (s->version >= 0x51)
        words(s, 1);
}

static void definition(state *s, int kind)
{
    words(s, 1);
    int again = word(s);
    if (again != kind && (again == 0 || again == 3))
        bad(s, "record kind changes from %d to %d", kind, again);
    if (s->version < 0x65)
        take(s, 0x1f);
    if (s->version < 0x3e)
        take(s, 8);
    if (s->version >= 0x41)
        words(s, 1);
    if (kind == 0) {
        if (s->version < 0x3c)
            words(s, 4);
        words(s, 1);
        if (s->version >= 0x4f)
            words(s, 4);
    } else if (kind == 1) {
        if (s->version < 0x3c)
            words(s, 1);
    } else if (kind == 3) {
        int cols = s->version < 0x55 ? 6 : count(s, "column count", 6);
        for (int i = 0; i < cols; i++) {
            words(s, 1);
            int c = records(s, "column length", 16);
            while (c--) {
                heap(s, 64);
                effect(s);
            }
        }
    }
}

static void unit(state *s)
{
    size_t size = s->version < 0x48 ? 0x20 : s->version < 0x49 ? 0x24 : s->version < 0x65 ? 0x28
                  : s->version < 0x67 ? 0x48 : 0x4c;
    const uint8_t *raw = take(s, size);
    int id, def;
    memcpy(&id, raw + 0x10, 4);
    memcpy(&def, raw + 0x14, 4);
    if (id == INT32_MAX)
        odd(s, "unit id %d", id);
    if (size >= 0x48)
        ended(s, raw + 0x28, 0x20, "unit name");
    if (s->version < 0x37 ? def != -1 : def != 0) {
        int kind = within(s, word(s), 0, 3, "record kind");
        definition(s, kind);
    }
    int effects = records(s, "effect count", 16);
    while (effects--) {
        heap(s, 64);
        effect(s);
    }
    if (s->version >= 0x3e) {
        int items = records(s, "item count", 12);
        while (items--) {
            heap(s, 64);
            words(s, 3);
            if (s->version >= 0x4b)
                words(s, 1);
            if (s->version >= 0x58)
                words(s, 1);
        }
    }
}

static void army(state *s)
{
    heap(s, 4096);
    sprite_head(s, 0);
    words(s, 1);
    int owner = word(s);
    if (owner < 0 || owner >= 16)
        odd(s, "army owner %d", owner);
    int units = count(s, "unit count", ARMY_UNITS);
    words(s, 1);
    for (int i = 0; i < units; i++)
        unit(s);
    words(s, 4);
    int len = word(s);
    if (len > 0) {
        const uint8_t *path = take(s, (size_t)len);
        if (s->keep)
            s->r->reads[s->r->nreads - 1] |= LOM_STATE_SKIPPABLE;
        int end = 0;
        while (end < len && !(path[end] & 8))
            end++;
        if (end == len)
            bad(s, "army path of %d steps has no end", len);
        if (len > 4096 || end != len - 1)
            odd(s, "army path of %d steps ends at step %d", len, end);
    }
    if (s->version < 0x3f)
        words(s, 4);
    words(s, 3);
    take(s, 0x58);
    if (s->version < 0x33)
        return;
    words(s, 1);
    if (s->version >= 0x38)
        words(s, 1);
    if (s->version >= 0x3d)
        words(s, 6);
    if (s->version >= 0x42) {
        take(s, s->version >= 0x5d ? 4 : 1);
        take(s, 1);
    }
    if (s->version >= 0x59 && s->version <= 0x5b)
        words(s, 1);
    if (s->version >= 0x6a)
        take(s, 1);
}

static void garrison(state *s)
{
    if (word(s))
        army(s);
}

static void marker(state *s)
{
    sprite_head(s, 1);
    words(s, 1);
    if (s->version >= 0x62)
        skip(s, 2, 1);
    else
        words(s, 2);
    if (s->version >= 0x36) {
        words(s, 1);
        garrison(s);
    }
    if (s->version >= 0x4a)
        words(s, 1);
    if (s->version >= 0x60)
        take(s, 1);
    if (s->version >= 0x66) {
        const uint8_t *p = take(s, 2);
        int n = (int16_t)(p[0] | p[1] << 8);
        fits(s, n, 12, "marker list length");
        for (int i = 0; i < n; i++) {
            heap(s, 64);
            words(s, 2);
            garrison(s);
        }
    }
}

static void sized(state *s, int max, const char *what)
{
    int n = within(s, word(s), 0, max, what);
    if (n)
        take(s, (size_t)n);
}

static void building(state *s)
{
    sprite_head(s, 2);
    sized(s, 0x44, "building record length");
    words(s, 1);
    if (s->version >= 0x3b)
        garrison(s);
    if (s->version >= 0x5a)
        words(s, 1);
}

static void city(state *s)
{
    sprite_head(s, 3);
    if (s->version >= 0x34)
        sized(s, 0x2fc, "city record length");
    else
        take(s, 0x2bc);
    garrison(s);
    if (s->version >= 0x53) {
        int n = records(s, "city list length", 36);
        while (n--) {
            heap(s, 64);
            words(s, 1);
            take(s, 0x14);
            words(s, 3);
        }
    }
}

static void sprites(state *s)
{
    int n = records(s, "sprite count", 28);
    for (int i = 0; i < n; i++) {
        int cls = word(s);
        heap(s, 2048);
        switch (cls) {
        case 0: army(s); break;
        case 1: marker(s); break;
        case 2: building(s); break;
        case 3: city(s); break;
        case 4: sprite_head(s, 4); words(s, 11); break;
        case 7: sprite_head(s, 7); words(s, 3); take(s, 8); words(s, 6); break;
        case 8: sprite_head(s, 8); break;
        case 9: sprite_head(s, 9); take(s, 0x5c); words(s, 10); break;
        default: bad(s, "unknown sprite type %d", cls);
        }
        s->r->sprites++;
    }
}

static void bits(state *s)
{
    int n = word(s);
    if (n < -31)
        bad(s, "bit set size %d is out of range", n);
    int w = (int)(((int64_t)n + 31) >> 5);
    fits(s, w, 4, "bit set words");
    if (w > 0) {
        heap(s, (size_t)w * 4 + 4096);
        take(s, (size_t)w * 4);
    }
}

static void holding(state *s)
{
    words(s, 3);
    if (s->version < 0x6b)
        words(s, 1);
    int n = records(s, "holding count", 20);
    while (n--) {
        heap(s, 64);
        words(s, 5);
    }
    if (s->version >= 0x4e) {
        take(s, 0x28);
        take(s, 0x34);
        words(s, 2);
        bits(s);
    }
    if (s->version >= 0x5b)
        words(s, 1);
    if (s->version >= 0x6b)
        words(s, 1);
}

static void player(state *s)
{
    words(s, 3);
    int nodes = records(s, "node count", 24);
    while (nodes--) {
        heap(s, 64);
        words(s, 6);
    }
    for (int i = 0; i < 16; i++)
        holding(s);
    words(s, 1);
    words(s, 2);
    int n = records(s, "table length", 1);
    heap(s, (size_t)n * 32);
    if (s->version >= 0x38) {
        int k = s->version >= 0x4d ? count(s, "value count", 33) : 0x13;
        words(s, k);
        if (s->version >= 0x5b)
            take(s, 0x40);
    }
    if (s->version >= 0x39)
        words(s, 15);
    if (s->version >= 0x44)
        words(s, 1);
    bits(s);
    if (s->version >= 0x4c)
        take(s, 0x1f);
    if (s->version >= 0x56)
        words(s, 1);
    if (s->version >= 0x68)
        take(s, 0xc80);
    if (s->version >= 0x6e)
        words(s, 2);
    if (s->version >= 0x6f)
        words(s, 1);
    s->r->players++;
}

static void players(state *s)
{
    int i, rounds = 0;
    while ((i = word(s)) != -1) {
        within(s, i, 0, 15, "player number");
        if (++rounds > 16)
            bad(s, "player listed twice");
        player(s);
    }
    if (s->version >= 0x5e)
        for (i = 0; i < 8; i++) {
            int v = word(s);
            if (v < -1 || v > 1000)
                odd(s, "player colour %d", v);
        }
}

static void map(state *s)
{
    int w = within(s, word(s), 8, INT32_MAX, "map width");
    int h = within(s, word(s), 8, INT32_MAX, "map height");
    grid(s, w, h, 8, "map");
    s->cells = w * h;
    heap(s, (size_t)s->cells * 64);
    int chunk = word(s);
    for (int i = 0; i < s->cells; i += 64) {
        if (chunk != 8)
            bad(s, "map block size %d", chunk);
        take(s, 0x200);
    }
    if (s->version >= 0x32) {
        if (word(s) != s->cells)
            bad(s, "map location count differs from the map");
        words(s, s->cells);
        if (s->version >= 0x64)
            words(s, 1);
    }
}

static void misc(state *s)
{
    words(s, 3);
    if (s->version >= 0x50) {
        int n = word(s);
        int size = within(s, word(s), 0, 0xc, "history entry size");
        if (n > 0 && !size)
            bad(s, "history entries are empty");
        if (n < -1)
            bad(s, "history length %d is out of range", n);
        if (size)
            fits(s, n, (size_t)size, "history length");
        for (int i = 0; i < n; i++) {
            heap(s, 32);
            take(s, (size_t)size);
        }
    }
    if (s->version >= 0x52)
        words(s, 2);
    if (s->version >= 0x57)
        take(s, 0x20);
    if (s->version >= 0x61) {
        words(s, 1);
        if (word(s) != s->env->quest_cap)
            bad(s, "quest table size differs from this game");
        words(s, 1);
        if (s->env->quest_cap > 0)
            take(s, (size_t)s->env->quest_cap * 4);
    }
    if (s->version >= 0x69)
        take(s, 0xc8);
    if (s->version >= 0x6c)
        words(s, 1);
}

static void overlay(state *s)
{
    heap(s, 512);
    if (s->version < 0x39)
        words(s, 1);
    else
        skip(s, 2, 1);
    int n = *take(s, 1);
    if (n)
        ended(s, take(s, (size_t)n), (size_t)n, "region name");
    words(s, 1);
    skip(s, 6, 0x40);
}

static void regions(state *s)
{
    int w = word(s), h = word(s);
    if (w && h) {
        within(s, w, 1, INT32_MAX, "region width");
        within(s, h, 1, INT32_MAX, "region height");
        grid(s, w, h, 6, "region map");
        size_t bytes = (size_t)w * (size_t)h * 6;
        heap(s, bytes);
        take(s, bytes);
    }
    int n = within(s, word(s), 1, INT32_MAX - 1, "region count");
    fits(s, n + 1, 391, "region count");
    for (int i = 0; i <= n; i++)
        overlay(s);
}

static int list_length(state *s, size_t least)
{
    int n = records(s, "alarm count", least);
    heap(s, (size_t)n * 256);
    s->r->alarms += n;
    return n;
}

static void alarms(state *s)
{
    int n;
    for (n = list_length(s, 29); n; n--) {
        words(s, 4);
        script_name(s);
        arguments(s);
        words(s, 1);
    }
    for (n = list_length(s, 33); n; n--) {
        words(s, 5);
        script_name(s);
        arguments(s);
        words(s, 1);
    }
    for (n = list_length(s, 13); n; n--) {
        script_name(s);
        arguments(s);
        words(s, 1);
    }
    for (n = list_length(s, 22); n; n--) {
        script_name(s);
        words(s, 1);
        script_name(s);
        arguments(s);
        words(s, 1);
    }
    if (s->version >= 0x45)
        for (n = list_length(s, 25); n; n--) {
            words(s, 3);
            script_name(s);
            arguments(s);
            words(s, 1);
        }
    if (s->version >= 0x46)
        for (n = list_length(s, 29); n; n--) {
            words(s, 4);
            script_name(s);
            arguments(s);
            int brain = word(s);
            if (brain < 0)
                bad(s, "brain number %d is out of range", brain);
            if (brain >= 1 << 24)
                odd(s, "brain number %d", brain);
        }
}

static int section(state *s, int tag, const char *name)
{
    s->section = name;
    if (memcmp(take(s, 8), s->env->tags[tag], 7))
        bad(s, "section is missing or out of order");
    return 1;
}

static void whole(state *s)
{
    section(s, 5, "version");
    s->version = within(s, word(s), 1, s->env->version, "save version");
    section(s, 8, "header");
    int len = within(s, word(s), 1, 0xa4, "header length");
    ended(s, take(s, (size_t)len), (size_t)len < 0x20 ? (size_t)len : 0x20, "header name");
    if (s->version >= 99)
        take(s, 0x240);
    section(s, 0, "map");
    map(s);
    section(s, 1, "sprites");
    sprites(s);
    section(s, 2, "users");
    skip(s, 8, 0x310);
    section(s, 3, "game");
    misc(s);
    section(s, 4, "players");
    players(s);
    section(s, 6, "regions");
    regions(s);
    section(s, 7, "alarms");
    alarms(s);
    s->section = "";
    if (s->at != s->n)
        bad(s, "has data after the end");
}

int lom_state_check(const uint8_t *data, size_t size, const lom_state_env *env, lom_state_report *report,
                    int keep_reads)
{
    memset(report, 0, sizeof *report);
    state *s = calloc(1, sizeof *s);
    if (!s)
        return 0;
    s->p = data;
    s->n = size;
    s->env = env;
    s->r = report;
    s->keep = keep_reads;
    s->section = "";
    int ok = 0;
    if (!setjmp(s->out)) {
        if (env->strict && size > FILE_MAX)
            bad(s, "is too large");
        whole(s);
        ok = 1;
    }
    report->end = s->at;
    for (int i = 0; i < s->new_names; i++)
        free(s->added[i]);
    free(s->added);
    free(s);
    return ok;
}
