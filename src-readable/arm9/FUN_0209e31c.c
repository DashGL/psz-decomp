// FUN_0209e31c - readable. matched: src/arm9/FUN_0209e31c.c
/* Return nonzero if a character class descriptor has an out-of-range race, variant, or gender. */
#include <psz_ui_v3.h>

s32 CharClassDesc_IsInvalid(const CharClassDesc *desc)
{
    if (desc->race < 0 || desc->race >= CHAR_CLASS_RACE_COUNT)
        return 1;
    if (desc->variant < 0 || desc->variant >= CHAR_CLASS_VARIANT_COUNT)
        return 1;
    if (desc->gender < 0 || desc->gender >= CHAR_CLASS_GENDER_COUNT)
        return 1;
    return 0;
}
