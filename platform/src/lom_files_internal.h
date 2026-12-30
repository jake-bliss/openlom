#ifndef LOM_FILES_INTERNAL_H
#define LOM_FILES_INTERNAL_H

#include <SDL3/SDL.h>
#include <stddef.h>

#define PATH_MAX_LOM 1024
#define UNDER_MAX 65

#ifdef SDL_PLATFORM_WINDOWS
#define LOM_NATIVE_SEP '\\'
#else
#define LOM_NATIVE_SEP '/'
#endif

static inline bool is_sep(char c) { return c == '/' || c == '\\'; }

static inline bool stat_raw(const char *p, SDL_PathInfo *pi) { return SDL_GetPathInfo(p, pi); }

int lom_files_prepare(const char *in, char *out, size_t n);
int lom_files_translate(const char *in, char *out, size_t n);

enum { W_MODIFY, W_APPEND, W_TRUNC };

struct enum_acc {
    char (*names)[260];
    int n, cap;
};

const char *lom_files_base(void);
bool lom_files_in_match(void);
void lom_files_layered_read(const char *path, char *out, size_t n);
int lom_files_layered_write(const char *path, char *out, size_t n, int intent);
int lom_files_layered_remove(const char *path);
int lom_files_merge_layers(const char *dir, struct enum_acc *acc, char (*dirs)[PATH_MAX_LOM], int **from);

void lom_files_resolve_in(const char *root, const char *rel, char *out, size_t n);
void lom_files_trim_seps(char *s);
void lom_files_fold_plain(const char *path, char *out, size_t n);
bool lom_files_parent_exists(const char *rp);
int lom_files_missing_code(const char *rp);
bool lom_files_permitted(const char *path, bool write);
int lom_files_confine_count(void);

#endif
