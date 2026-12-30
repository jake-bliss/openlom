#pragma once
struct W2Ln {
    int edit_box_scroll_up() __asm__("__ZN4G6Tx18edit_box_scroll_upEv");
    int edit_box_line_count() __asm__("__ZN4G6Tx19edit_box_line_countEv");
    int edit_box_visible_lines() __asm__("__ZN4G6Tx22edit_box_visible_linesEv");
    int edit_box_scroll_down() __asm__("__ZN4G6Tx20edit_box_scroll_downEv");
    int edit_box_start_line() __asm__("__ZN4G6Tx19edit_box_start_lineEv");
};
