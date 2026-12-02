// FUN_020ae500 - readable. matched: src/arm9/FUN_020ae500.c
/* Format a text layout block using zero as the default trailing flag parameter. */
#include <psz_ui_v3.h>

s32 TextLayout_FormatDefault(void *layout, u32 width, s32 flags)
{
    return TextLayout_Format(layout, width, flags, 0);
}
