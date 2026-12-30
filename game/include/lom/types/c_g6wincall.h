#pragma once

struct G6WinCall {
    int dialog_contains_child(unsigned) __asm__("__ZN5G6Win21dialog_contains_childEj");
    void dialog_set_focus_item(int) __asm__("__ZN5G6Win21dialog_set_focus_itemEi");
};
