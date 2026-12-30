#include "lom_version.h"
#include "mods.h"
#include <stdio.h>
#include <string.h>

int lom_mod_id_ok(const char *id)
{
    size_t n = strlen(id);
    if (!n || n > LOM_MOD_ID) return 0;
    for (size_t i = 0; i < n; i++) {
        char c = id[i];
        if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || (i && (c == '.' || c == '_' || c == '-')))) return 0;
    }
    return 1;
}

static void trouble(lom_mod *m, const char *what, const char *detail)
{
    if (!m->problem[0]) snprintf(m->problem, sizeof m->problem, "%s%s%.100s", what, detail ? ": " : "", detail ? detail : "");
}

/* "1.2.3" or "1.2.3-test4"; a test build comes before the release it leads to. */
static int version_parts(const char *s, long out[4])
{
    static const char *const before[] = {"", ".", ".", "-test"};
    out[3] = 1000000;
    for (int i = 0; i < 4; i++) {
        if (i == 3 && !*s) return 1;
        if (strncmp(s, before[i], strlen(before[i]))) return 0;
        s += strlen(before[i]);
        size_t n = strspn(s, "0123456789");
        if (!n || n > 6) return 0;
        out[i] = 0;
        for (; n; n--) out[i] = out[i] * 10 + (*s++ - '0');
    }
    return !*s;
}

const char *lom_mod_version_problem(const char *min_openlom)
{
    long want[4], have[4] = {LOM_VERSION_MAJOR, LOM_VERSION_MINOR, LOM_VERSION_PATCH, LOM_VERSION_TEST};
    if (!version_parts(min_openlom, want)) return "cannot read min_openlom";
    for (int i = 0; i < 4; i++)
        if (want[i] != have[i]) return want[i] > have[i] ? "needs a newer openlom" : NULL;
    return NULL;
}

static void check_version(lom_mod *m)
{
    const char *problem = lom_mod_version_problem(m->min_openlom);
    if (problem) trouble(m, problem, m->min_openlom);
}

static void take(lom_mod *m, char *dst, size_t cap, const char *key, const char *value)
{
    if (strlen(value) >= cap) trouble(m, "value too long", key);
    else strcpy(dst, value);
}

static int word(lom_mod *m, const char *key, const char *value, const char *const *words, int count)
{
    for (int i = 0; i < count; i++)
        if (strcmp(value, words[i]) == 0) return i;
    trouble(m, "unknown value for", key);
    return 0;
}

static void check_list(lom_mod *m, const char *key, const char *list)
{
    char id[LOM_MOD_ID + 2];
    while (*list) {
        size_t n = strcspn(list, ", \t");
        if (n) {
            snprintf(id, sizeof id, "%.*s", (int)(n > LOM_MOD_ID + 1 ? LOM_MOD_ID + 1 : n), list);
            if (!lom_mod_id_ok(id)) trouble(m, "bad mod id in", key);
        }
        list += n;
        list += strspn(list, ", \t");
    }
}

static void field(lom_mod *m, const char *key, const char *value, int *format, int *minimum)
{
    static const char *const kinds[] = {"art", "data", "total"};
    static const char *const saves[] = {"shared", "own"};
    static const char *const modes[] = {"any", "classic", "enhanced"};
    if (!strcmp(key, "format")) *format = strcmp(value, "1") ? -1 : 1;
    else if (!strcmp(key, "id")) take(m, m->id, sizeof m->id, key, value);
    else if (!strcmp(key, "name")) take(m, m->name, sizeof m->name, key, value);
    else if (!strcmp(key, "author")) take(m, m->author, sizeof m->author, key, value);
    else if (!strcmp(key, "version")) take(m, m->version, sizeof m->version, key, value);
    else if (!strcmp(key, "description")) take(m, m->description, sizeof m->description, key, value);
    else if (!strcmp(key, "min_openlom")) {
        *minimum = 1;
        take(m, m->min_openlom, sizeof m->min_openlom, key, value);
    }
    else if (!strcmp(key, "requires")) take(m, m->requires_ids, sizeof m->requires_ids, key, value);
    else if (!strcmp(key, "conflicts")) take(m, m->conflicts, sizeof m->conflicts, key, value);
    else if (!strcmp(key, "after")) take(m, m->after, sizeof m->after, key, value);
    else if (!strcmp(key, "kind")) m->kind = word(m, key, value, kinds, 3);
    else if (!strcmp(key, "saves")) m->own_saves = word(m, key, value, saves, 2);
    else if (!strcmp(key, "mode")) m->mode = word(m, key, value, modes, 3);
}

void lom_mod_parse(const char *text, size_t len, const char *folder, lom_mod *out)
{
    char line[1400];
    int format = 0, minimum = 0;
    size_t at = 0;
    memset(out, 0, sizeof *out);
    out->kind = LOM_MOD_DATA;
    if (len >= 3 && !memcmp(text, "\xef\xbb\xbf", 3)) at = 3;
    while (at < len) {
        size_t end = at;
        while (end < len && text[end] != '\r' && text[end] != '\n') end++;
        size_t n = end - at;
        if (n >= sizeof line) trouble(out, "line too long in mod.ini", 0);
        else {
            memcpy(line, text + at, n);
            line[n] = 0;
            if (strlen(line) != n) trouble(out, "mod.ini is not text", 0);
            char *key = line + strspn(line, " \t");
            char *eq = strchr(key, '=');
            if (*key && *key != '#' && *key != ';' && eq) {
                char *value = eq + 1 + strspn(eq + 1, " \t");
                char *stop = value + strlen(value);
                while (stop > value && (stop[-1] == ' ' || stop[-1] == '\t')) *--stop = 0;
                while (eq > key && (eq[-1] == ' ' || eq[-1] == '\t')) eq--;
                *eq = 0;
                field(out, key, value, &format, &minimum);
            }
        }
        at = end + 1;
    }
    if (format != 1) trouble(out, format ? "made for a newer openlom" : "mod.ini has no format=1", 0);
    if (!out->id[0]) trouble(out, "mod.ini has no id", 0);
    else if (!lom_mod_id_ok(out->id)) trouble(out, "bad id", out->id);
    else if (folder && strcmp(out->id, folder)) trouble(out, "id differs from the folder name", out->id);
    if (!out->name[0]) trouble(out, "mod.ini has no name", 0);
    if (!out->version[0]) trouble(out, "mod.ini has no version", 0);
    if (minimum) check_version(out);
    check_list(out, "requires", out->requires_ids);
    check_list(out, "conflicts", out->conflicts);
    check_list(out, "after", out->after);
    if (out->kind != LOM_MOD_ART) out->own_saves = 1;
    if (folder) snprintf(out->id, sizeof out->id, "%.*s", LOM_MOD_ID, folder);
}

static int listed(const char *list, const char *id)
{
    size_t want = strlen(id);
    while (*list) {
        size_t n = strcspn(list, ", \t");
        if (n == want && !memcmp(list, id, n)) return 1;
        list += n;
        list += strspn(list, ", \t");
    }
    return 0;
}

static int find(const lom_mod *mods, int count, const char *id)
{
    for (int i = 0; i < count; i++)
        if (!mods[i].problem[0] && !strcmp(mods[i].id, id)) return i;
    return -1;
}

static void drop_unmet(lom_mod *mods, int count)
{
    for (int again = 1; again;) {
        again = 0;
        for (int i = 0; i < count; i++) {
            const char *list = mods[i].requires_ids;
            while (!mods[i].problem[0] && *list) {
                char id[LOM_MOD_ID + 1];
                size_t n = strcspn(list, ", \t");
                snprintf(id, sizeof id, "%.*s", (int)(n > LOM_MOD_ID ? LOM_MOD_ID : n), list);
                if (n && find(mods, count, id) < 0) {
                    trouble(&mods[i], "needs a mod that is not on", id);
                    again = 1;
                }
                list += n;
                list += strspn(list, ", \t");
            }
        }
    }
}

static int must_follow(const lom_mod *later, const lom_mod *earlier)
{
    return listed(later->after, earlier->id) || listed(later->requires_ids, earlier->id);
}

int lom_mods_resolve(lom_mod *mods, int count, int *apply)
{
    int done[LOM_MOD_LIMIT] = {0};
    int n = 0, left = 0;
    for (int i = 0; i < count; i++)
        for (int j = 0; j < i; j++)
            if (!mods[i].problem[0] && !mods[j].problem[0] && !strcmp(mods[i].id, mods[j].id))
                trouble(&mods[i], "listed twice", 0);
    drop_unmet(mods, count);
    for (int i = 0; i < count; i++)
        for (int j = i + 1; j < count; j++)
            if (!mods[i].problem[0] && !mods[j].problem[0] &&
                (listed(mods[i].conflicts, mods[j].id) || listed(mods[j].conflicts, mods[i].id)))
                trouble(&mods[j], "conflicts with", mods[i].id);
    for (int i = 0, total = -1; i < count; i++)
        if (!mods[i].problem[0] && mods[i].kind == LOM_MOD_TOTAL) {
            if (total >= 0) trouble(&mods[i], "only one whole-game mod can be on; also on", mods[total].id);
            else total = i;
        }
    drop_unmet(mods, count);
    for (int i = 0; i < count; i++) left += !mods[i].problem[0];
    while (n < left) {
        int pick = -1;
        for (int i = count - 1; i >= 0 && pick < 0; i--) {
            if (mods[i].problem[0] || done[i]) continue;
            int free_to_go = 1;
            for (int j = 0; j < count; j++)
                if (j != i && !mods[j].problem[0] && !done[j] && must_follow(&mods[i], &mods[j])) free_to_go = 0;
            if (free_to_go) pick = i;
        }
        for (int i = count - 1; i >= 0 && pick < 0; i--)
            if (!mods[i].problem[0] && !done[i]) pick = i;
        done[pick] = 1;
        apply[n++] = pick;
    }
    return n;
}
