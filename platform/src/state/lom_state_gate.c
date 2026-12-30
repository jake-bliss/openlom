#include "../native/lom_native.h"
#include "lom_state_check.h"
#include <stdlib.h>
#include <string.h>

extern char g_5aa12c[];
extern char g_55b168[];
extern int save_version;
extern void (*lom_fread_seen)(FILE *f);
extern void lom_message_box(const char *title, const char *text);

enum { QUEST_LIST = 31472 };

extern size_t lom_block_size(const void *p);
extern unsigned long lom_state_vm_blocks(const void **out, unsigned long max);

static const void **blocks;
static size_t nblocks;
static int blocks_stale = 1;

static int by_address(const void *a, const void *b)
{
    uintptr_t x = (uintptr_t)*(const void *const *)a, y = (uintptr_t)*(const void *const *)b;
    return x < y ? -1 : x > y;
}

int lom_state_live(const void *p, unsigned long need)
{
    if (blocks_stale) {
        nblocks = lom_state_vm_blocks(0, 0);
        free(blocks);
        blocks = malloc((nblocks ? nblocks : 1) * sizeof *blocks);
        if (!blocks) {
            nblocks = 0;
            return 0;
        }
        lom_state_vm_blocks(blocks, nblocks);
        qsort(blocks, nblocks, sizeof *blocks, by_address);
        blocks_stale = 0;
    }
    return bsearch(&p, blocks, nblocks, sizeof *blocks, by_address) && lom_block_size(p) >= need;
}

static void note(void *ctx, const char *text)
{
    (void)ctx;
    fprintf(stderr, "state: %s\n", text);
}

static int name_kind(void *ctx, const char *name)
{
    (void)ctx;
    const char *reaches = 0;
    int kind = lom_state_name_kind(name, &reaches);
    if (reaches)
        fprintf(stderr, "state: %s reaches %s\n", name, reaches);
    return kind;
}

static lom_state_env environment(int strict)
{
    lom_state_env env;
    memset(&env, 0, sizeof env);
    blocks_stale = 1;
    for (int i = 0; i < 9; i++)
        memcpy(env.tags[i], g_55b168 + i * 8, 8);
    env.version = save_version;
    memcpy(&env.quest_cap, g_5aa12c + QUEST_LIST, 4);
    env.strict = strict;
    env.note = note;
    if (lom_state_name_room() >= 0) {
        env.name_kind = name_kind;
        env.name_room = lom_state_name_room();
    }
    return env;
}

static size_t *expected, *actual;
static size_t nexpected, nactual, actual_cap;
static FILE *watched;

static void seen(FILE *f)
{
    if (f != watched)
        return;
    if (nactual == actual_cap) {
        actual_cap = actual_cap ? actual_cap * 2 : 4096;
        actual = realloc(actual, actual_cap * sizeof *actual);
        if (!actual)
            abort();
    }
    actual[nactual++] = (size_t)ftell(f);
}

static int vet(FILE *f, int strict, int keep_reads, char *why, int why_size, lom_state_report *report)
{
    lom_state_env env = environment(strict);
    memset(report, 0, sizeof *report);
    snprintf(why, (size_t)why_size, "cannot be read");
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (size < 0 || (strict && size > 64 << 20))
        return 0;
    uint8_t *data = malloc(size ? (size_t)size : 1);
    int ok = 0;
    if (data && (!size || fread(data, 1, (size_t)size, f) == (size_t)size)) {
        ok = lom_state_check(data, (size_t)size, &env, report, keep_reads);
        snprintf(why, (size_t)why_size, "%s", ok ? "" : report->why);
    }
    free(data);
    fseek(f, 0, SEEK_SET);
    return ok;
}

int lom_state_vet_match(const char *path, char *why, int why_size)
{
    FILE *f = lom_crt_fopen(path, "rb");
    if (!f) {
        snprintf(why, (size_t)why_size, "cannot be opened");
        return 0;
    }
    lom_state_report report;
    int ok = vet(f, 1, 0, why, why_size, &report);
    fclose(f);
    return ok;
}

int lom_state_gate(void *file, char *why, int why_size)
{
    FILE *f = (FILE *)file;
    int verify = getenv("LOM_STATE_VERIFY") != 0;
    lom_state_report report;
    int ok = vet(f, 0, verify, why, why_size, &report);
    if (!ok) {
        char text[256];
        snprintf(text, sizeof text, "This game cannot be loaded. It is damaged: %s.", why);
        lom_message_box("Lords of Magic", text);
    }
    free(expected);
    expected = 0;
    watched = 0;
    if (verify && ok) {
        expected = report.reads;
        nexpected = report.nreads;
        nactual = 0;
        watched = f;
        lom_fread_seen = seen;
        fprintf(stderr, "state: checked sprites=%d players=%d alarms=%d end=%zu\n", report.sprites, report.players,
                report.alarms, report.end);
    } else {
        free(report.reads);
    }
    return ok;
}

void lom_state_gate_done(int loaded)
{
    if (!watched)
        return;
    lom_fread_seen = 0;
    watched = 0;
    size_t i = 0, j = 0, dropped = 0;
    while (j < nexpected) {
        if (i < nactual && actual[i] == (expected[j] & ~LOM_STATE_SKIPPABLE))
            i++;
        else if (expected[j] & LOM_STATE_SKIPPABLE)
            dropped++;
        else
            break;
        j++;
    }
    if (loaded && (j != nexpected || i != nactual)) {
        fprintf(stderr, "state: reads differ at %zu: loader %zu (%zu reads), check %zu (%zu reads)\n", i,
                i < nactual ? actual[i] : 0, nactual, j < nexpected ? expected[j] & ~LOM_STATE_SKIPPABLE : 0, nexpected);
        abort();
    }
    fprintf(stderr, "state: loaded=%d reads=%zu of %zu agree, %zu army paths dropped\n", loaded, i, nexpected, dropped);
}
