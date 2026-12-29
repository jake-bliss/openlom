#ifndef LOM_STATE_CHECK_H
#define LOM_STATE_CHECK_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { LOM_NAME_UNKNOWN, LOM_NAME_UNDEFINED, LOM_NAME_DATA, LOM_NAME_SAFE, LOM_NAME_HARMFUL, LOM_NAME_OPERATOR };

typedef struct lom_state_env {
    char tags[9][8];
    int version;
    int quest_cap;
    int name_room;
    int strict;
    int (*name_kind)(void *ctx, const char *name);
    void (*note)(void *ctx, const char *text);
    void *ctx;
} lom_state_env;

#define LOM_STATE_SKIPPABLE ((size_t)1 << (sizeof(size_t) * 8 - 1))

typedef struct lom_state_report {
    char why[160];
    size_t end;
    int warnings, sprites, players, alarms;
    size_t *reads;
    size_t nreads;
} lom_state_report;

int lom_state_check(const uint8_t *data, size_t size, const lom_state_env *env, lom_state_report *report,
                    int keep_reads);

int lom_state_vet_match(const char *path, char *why, int why_size);
int lom_state_gate(void *file, char *why, int why_size);
void lom_state_gate_done(int loaded);

int lom_state_name_kind(const char *name, const char **reaches);
int lom_state_name_room(void);

#ifdef __cplusplus
}
#endif

#endif
