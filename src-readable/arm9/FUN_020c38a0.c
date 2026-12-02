// FUN_020c38a0 - readable. matched: src/arm9/FUN_020c38a0.c
/* Dispatch a tagged PSZ text string (after 2-byte header) to narrow or wide string rendering. */
#include <psz_engine.h>

#ifdef __cplusplus
extern "C" {
#endif

void TextLayer_DispatchStr(TextLayer *layer, const s8 *tagged_text, s32 pos_x, s32 pos_y, u32 color)
{
    s32 is_narrow = 0;

    if (*tagged_text == TEXT_CTRL_MODE_NARROW)
        is_narrow = 1;
    if (is_narrow == 1)
        TextLayer_DrawControlStr(layer, tagged_text + TEXT_HEADER_SKIP, pos_x, pos_y, color);
    else
        TextLayer_DrawWideStr(layer, tagged_text + TEXT_HEADER_SKIP, pos_x, pos_y, color);
}

#ifdef __cplusplus
}
#endif
