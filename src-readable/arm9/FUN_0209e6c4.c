// FUN_0209e6c4 - readable. matched: src/arm9/FUN_0209e6c4.c
/* Copy a character appearance descriptor's header bytes, style word, colors, and trailing block. */
#include <psz_ui_v3.h>

CharAppearanceDesc *CharAppearanceDesc_Copy(CharAppearanceDesc *dst, const CharAppearanceDesc *src)
{
    dst->head_bytes[0] = src->head_bytes[0];
    dst->head_bytes[1] = src->head_bytes[1];
    dst->head_bytes[2] = src->head_bytes[2];
    dst->head_bytes[3] = src->head_bytes[3];
    dst->style_id = src->style_id;
    dst->color_bytes[0] = src->color_bytes[0];
    dst->color_bytes[1] = src->color_bytes[1];
    dst->color_bytes[2] = src->color_bytes[2];
    dst->color_bytes[3] = src->color_bytes[3];
    dst->extra = src->extra;
    return dst;
}
