#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/direct.h"
struct RlFont47f420 { int f47f420(char *, int, int, int) __asm__("__ZN5G5Txt21font_text_fits_heightEPKciii"); };
int G6Tx::edit_box_text_overflows()
{
    if (font == 0) {
        OutputDebugStringA("TooBig - m_font==NULL\r\n");
        return 1;
    }
    if (((RlFont47f420 *)font)->f47f420(text, x, y, cur) == 0) {
        if ((fl & 1) == 0)
            return 1;
        edit_box_scroll_down();
    }
    return 0;
}
