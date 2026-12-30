#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
void G4CBb::edit_mode_set(int p)
{
    if (p != 0) {
        while (head != 0) {
            G4CLnk *n = head->next;
            head->dialog_close(-1);
            head = n;
        }
        ((G4CB5 *)tail)->edit_input_enable();
        return;
    }
    ((G4CB6 *)tail)->edit_input_disable();
}
