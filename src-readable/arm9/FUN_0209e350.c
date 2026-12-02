// FUN_0209e350 - readable. matched: src/arm9/FUN_0209e350.c
/* Flatten a character class descriptor's race, gender, and variant into a linear class index. */
#include <psz_ui_v3.h>

s32 CharClassDesc_FlattenIndex(const CharClassDesc *desc)
{
    s32 flat_idx = 0;

    if (desc->race == CHAR_CLASS_RACE_HUMAN)
        flat_idx = desc->gender + 2 * desc->variant;
    else if (desc->race == CHAR_CLASS_RACE_NEWMAN)
        flat_idx = CHAR_CLASS_NEWMAN_OFFSET + desc->variant + desc->gender;
    else if (desc->race == CHAR_CLASS_RACE_CAST)
        flat_idx = desc->gender + (CHAR_CLASS_CAST_OFFSET + 2 * desc->variant);
    return flat_idx;
}
