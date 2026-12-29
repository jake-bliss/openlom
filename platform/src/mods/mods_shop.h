#ifndef LOM_MODS_SHOP_H
#define LOM_MODS_SHOP_H

#include "mods_list.h"

enum { LOM_SHOP_INSTALL, LOM_SHOP_UPDATE, LOM_SHOP_HAVE, LOM_SHOP_IN_FILES };

typedef struct {
    lom_list list;
    int state[LOM_LIST_MAX];
    int busy;
    char told1[96], told2[96];
} lom_shop;

/* Whether this build knows a list to offer mods from. */
int lom_shop_offered(void);
/* Starts fetching the list. Nothing uses the network before this is called. */
void lom_shop_open(const char *mods);
void lom_shop_install(int i);
/* Moves the download or install on by one short wait. `cancel` stops a download and keeps what it has. */
void lom_shop_step(int cancel);
const lom_shop *lom_shop_state(void);

#endif
