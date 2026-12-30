#include "include/lom/unit.h"
#include "include/lom/game/script/machine.h"
#include "include/lom/lp64.h"
#include "lom_state_check.h"

extern "C" GameScript *game_script_vm;
extern "C" int lom_state_live(const void *p, unsigned long need);

namespace {

enum { NAME_SPARE = 64, WALK_MAX = 20000, ITEMS_MAX = 1 << 16 };

const char *const harmful_names[] = {
    "file", "closefile", "write", "dir", "run", "quit", "exitapp", "newgame", "savegame", "loadgame", "savemap",
    "loadmap", "savelevel", "loadlevel", "savescenariomap", "loadscenariomap", "savespecialmap", "loadspecialmap",
    "savebmp", "savelbm", "screencapture", "savescriptwindow", "saveconfig", "loadconfig", "savedefaultarmy",
    "savevirtualarmy", "savelighttables", "clearscriptoutputfile", "resetnetworking", "createnetworkgame",
    "joinnetworkgame",
};
enum { HARMFUL = sizeof harmful_names / sizeof *harmful_names };

struct walk {
    GameScript *vm;
    void *harmful[HARMFUL];
    const void *seen[WALK_MAX];
    int nseen;
};

NameRec *find_name(GameScript *vm, const char *name)
{
    NameRec *n = vm->name_root;
    while (n) {
        int c = strcmp(name, n->name);
        if (!c)
            break;
        n = c < 0 ? n->left : n->right;
    }
    return n;
}

int visited(walk *w, const void *p)
{
    unsigned at = (unsigned)(((unsigned long)p >> 4) % WALK_MAX);
    while (w->seen[at]) {
        if (w->seen[at] == p)
            return 1;
        at = (at + 1) % WALK_MAX;
    }
    if (w->nseen < WALK_MAX - 1) {
        w->seen[at] = p;
        w->nseen++;
    }
    return 0;
}

int reaches_harm(walk *w, ScriptValue v, int depth)
{
    if (depth > 200)
        return 0;
    switch (v.tag & 0xff) {
    case 9:
        for (int i = 0; i < HARMFUL; i++)
            if (w->harmful[i] && w->harmful[i] == v.p)
                return i + 1;
        return 0;
    case 5: {
        if ((v.tag & 0x100) || v.i < 0 || v.i >= w->vm->name_next)
            return 0;
        ScriptDictEntry *e = w->vm->dict_find_stack(v.tag, v.i);
        if (!e || visited(w, e))
            return 0;
        return reaches_harm(w, e->value, depth + 1);
    }
    case 6: {
        ScriptProc *proc = LOM_SVS(ScriptProc *, v);
        if (!lom_state_live(proc, sizeof *proc) || visited(w, proc))
            return 0;
        if (proc->count <= 0 || proc->count > ITEMS_MAX ||
            !lom_state_live(proc->items, proc->count * sizeof *proc->items))
            return 0;
        for (int i = 0; i < proc->count; i++) {
            int found = reaches_harm(w, proc->items[i], depth + 1);
            if (found)
                return found;
        }
        return 0;
    }
    }
    return 0;
}

ScriptDictEntry *lookup(GameScript *vm, const char *name, NameRec **rec)
{
    *rec = find_name(vm, name);
    return *rec ? vm->dict_find_stack(5, (*rec)->id) : 0;
}

}

extern "C" unsigned long lom_state_vm_blocks(const void **out, unsigned long max)
{
    unsigned long n = 0;
    for (AllocNode *a = game_script_vm ? game_script_vm->alloc_list : 0; a; a = a->next, n++)
        if (n < max)
            out[n] = a->block;
    return n;
}

extern "C" int lom_state_name_room(void)
{
    return game_script_vm ? game_script_vm->name_capacity - game_script_vm->name_next - NAME_SPARE : -1;
}

extern "C" int lom_state_name_kind(const char *name, const char **reaches)
{
    GameScript *vm = game_script_vm;
    NameRec *rec;
    ScriptDictEntry *e = lookup(vm, name, &rec);
    if (!e)
        return rec ? LOM_NAME_UNDEFINED : LOM_NAME_UNKNOWN;
    int type = e->value.tag & 0xff;
    if (type == 9)
        return LOM_NAME_OPERATOR;
    if (type != 6)
        return LOM_NAME_DATA;
    static walk w;
    for (int i = 0; i < WALK_MAX; i++)
        w.seen[i] = 0;
    w.nseen = 0;
    w.vm = vm;
    for (int i = 0; i < HARMFUL; i++) {
        NameRec *ignored;
        ScriptDictEntry *op = lookup(vm, harmful_names[i], &ignored);
        w.harmful[i] = op && (op->value.tag & 0xff) == 9 ? op->value.p : 0;
    }
    int found = reaches_harm(&w, e->value, 0);
    if (!found)
        return LOM_NAME_SAFE;
    *reaches = harmful_names[found - 1];
    return LOM_NAME_HARMFUL;
}
