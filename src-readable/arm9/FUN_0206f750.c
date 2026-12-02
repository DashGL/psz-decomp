// FUN_0206f750 - readable. matched: src/arm9/FUN_0206f750.c
/* Deep-copy a 100-byte FieldPlayerAppearance record (two strings, traits, colors, tail). */
#include <psz_field_ai.h>

FieldPlayerAppearance *PlayerAppearance_Copy(FieldPlayerAppearance *dst, const FieldPlayerAppearance *src)
{
    PSZ_Str16_Copy(dst->name_str, src->name_str);
    PSZ_Str16_Copy(dst->sub_str, src->sub_str);
    dst->race_flag = src->race_flag;
    dst->gender = src->gender;
    dst->body_type = src->body_type;
    dst->voice_type = src->voice_type;
    dst->colors = src->colors;
    dst->tail = src->tail;
    return dst;
}
