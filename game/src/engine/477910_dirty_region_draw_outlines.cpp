#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CRL::dirty_region_draw_outlines(G4CDr *d, unsigned a)
{
    int off = 0;
    int i = 0;
    if (0 < n) {
        do {
            d->f494e60(*(G4CR *)((char *)r + off), a);
            d->f494a50(((G4CR *)((char *)r + off))->l, ((G4CR *)((char *)r + off))->t, ((G4CR *)((char *)r + off))->r, ((G4CR *)((char *)r + off))->b, a);
            d->f494a50(((G4CR *)((char *)r + off))->r, ((G4CR *)((char *)r + off))->t, ((G4CR *)((char *)r + off))->l, ((G4CR *)((char *)r + off))->b, a);
            i++;
            off += 0x10;
        } while (i < n);
    }
}
