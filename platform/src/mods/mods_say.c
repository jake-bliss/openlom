#include "mods_screen_internal.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *lom_mods_text;
size_t lom_mods_text_len;
static size_t g_cap;

void lom_mods_say(const char *s)
{
    size_t n = strlen(s);
    if (lom_mods_text_len + n + 1 > g_cap) {
        size_t cap = (lom_mods_text_len + n + 1) * 2;
        char *t = realloc(lom_mods_text, cap);
        if (!t) return;
        lom_mods_text = t;
        g_cap = cap;
    }
    memcpy(lom_mods_text + lom_mods_text_len, s, n + 1);
    lom_mods_text_len += n;
}

void lom_mods_say_number(int v)
{
    char t[16];
    snprintf(t, sizeof t, "%d ", v);
    lom_mods_say(t);
}

/* Mod text is untrusted and ends up inside a script string: printable ASCII with no quote or backslash. */
static void clean(char *out, size_t cap, const char *in)
{
    size_t n = 0;
    for (; *in && n + 1 < cap; in++) {
        unsigned char c = (unsigned char)*in;
        if (c >= 0x80 && c < 0xc0) continue;
        out[n++] = c == '"' ? '\'' : c == '\\' ? '/' : c >= 32 && c < 127 ? (char)c : '?';
    }
    out[n] = 0;
}

/* One quoted line of at most `width` characters, ending in "..." when text was left out. */
void lom_mods_say_cut(const char *s, size_t width, int more)
{
    char t[1024];
    clean(t, sizeof t, s);
    if (width > LINE) width = LINE;
    if (strlen(t) > width || more) {
        size_t n = strlen(t);
        if (n > width - 3) n = width - 3;
        strcpy(t + n, "...");
    }
    lom_mods_say("\"");
    lom_mods_say(t);
    lom_mods_say("\"");
}

/* Where the next line starts: after the last space that fits. */
static size_t line_end(const char *s)
{
    size_t n = strlen(s);
    if (n <= LINE) return n;
    for (size_t i = LINE; i > LINE / 2; i--)
        if (s[i] == ' ') return i;
    return LINE;
}

void lom_mods_say_line(const char *text, int second)
{
    char t[1024], first[LINE + 1];
    clean(t, sizeof t, text);
    size_t end = line_end(t);
    snprintf(first, sizeof first, "%.*s", (int)end, t);
    if (!second) {
        lom_mods_say_cut(first, LINE, 0);
        return;
    }
    const char *rest = t + end;
    lom_mods_say_cut(rest + strspn(rest, " "), LINE, 0);
}
