#include "lom_platform.h"
#include <SDL3/SDL.h>
#ifdef __APPLE__
#include <malloc/malloc.h>
#endif
#include <stdlib.h>

#ifdef __APPLE__
void *lom_alloc(size_t bytes, bool zero) { (void)zero; return SDL_calloc(1, bytes ? bytes : 1); }
void lom_free(void *p) { SDL_free(p); }
size_t lom_block_size(const void *p) { return malloc_size(p); }
#else
typedef struct lom_block { struct lom_block *next; const void *p; size_t bytes; } lom_block;
static lom_block *g_blocks[1 << 16];
static SDL_SpinLock g_blocks_lock;

static lom_block **block_slot(const void *p)
{
    lom_block **at = &g_blocks[((uintptr_t)p >> 4) & 0xffff];
    while (*at && (*at)->p != p) at = &(*at)->next;
    return at;
}

void *lom_alloc(size_t bytes, bool zero)
{
    (void)zero;
    void *p = SDL_calloc(1, bytes ? bytes : 1);
    lom_block *b = p ? SDL_malloc(sizeof *b) : NULL;
    if (!b) { SDL_free(p); return NULL; }
    SDL_LockSpinlock(&g_blocks_lock);
    lom_block **at = block_slot(p);
    if (*at) { (*at)->bytes = bytes; SDL_free(b); }
    else { *b = (lom_block){NULL, p, bytes}; *at = b; }
    SDL_UnlockSpinlock(&g_blocks_lock);
    return p;
}

void lom_free(void *p)
{
    if (!p) return;
    SDL_LockSpinlock(&g_blocks_lock);
    lom_block **at = block_slot(p), *b = *at;
    if (b) *at = b->next;
    SDL_UnlockSpinlock(&g_blocks_lock);
    SDL_free(b);
    SDL_free(p);
}

static bool block_bytes(const void *p, size_t *bytes)
{
    SDL_LockSpinlock(&g_blocks_lock);
    lom_block *b = *block_slot(p);
    if (b) *bytes = b->bytes;
    SDL_UnlockSpinlock(&g_blocks_lock);
    return b != NULL;
}

size_t lom_block_size(const void *p)
{
    size_t bytes;
    return block_bytes(p, &bytes) ? bytes : 0;
}

static size_t vec_cookie_bytes(const void *a, size_t *bytes)
{
    for (size_t cookie = 8; cookie <= 16; cookie += 8)
        if (block_bytes((const char *)a - cookie, bytes)) return cookie;
    SDL_Log("lom: %p is not an array from new[]", a);
    abort();
}

size_t lom_vec_cookie(const void *a)
{
    size_t bytes;
    return vec_cookie_bytes(a, &bytes);
}

size_t lom_vec_elsize(const void *a)
{
    size_t bytes, cookie = vec_cookie_bytes(a, &bytes), count = *(const size_t *)((const char *)a - 8);
    return count ? (bytes - cookie) / count : 0;
}

void *lom_array_new(size_t bytes) __asm__("_Znam");
void *lom_array_new(size_t bytes) { void *p = lom_alloc(bytes, false); if (!p) abort(); return p; }
void lom_array_delete(void *p) __asm__("_ZdaPv");
void lom_array_delete(void *p) { lom_free(p); }
void lom_array_delete_sized(void *p, size_t bytes) __asm__("_ZdaPvm");
void lom_array_delete_sized(void *p, size_t bytes) { (void)bytes; lom_free(p); }
#endif
