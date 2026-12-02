// FUN_0207a3f4 - readable. matched: src/arm9/FUN_0207a3f4.c
/* Fetch the primary or alternate 6-byte parameter slice for a technique type and clamped level. */
#include <psz_menu_sys.h>

void TechParam_GetTierEntry(TechParamSlice *out_slice, s32 tech_type, s32 tech_level, s32 use_alt)
{
    TechParamSlice copied_slice;
    TechParamRecord param_rec;
    if (tech_level < TECH_LEVEL_MIN || tech_level > TECH_LEVEL_MAX)
        tech_level = TECH_LEVEL_MIN;
    param_rec = *TechParam_LookupRecord(tech_type, tech_level);
    if (use_alt)
        TechParam_CopySlice(&copied_slice, &param_rec.alternate);
    else
        TechParam_CopySlice(&copied_slice, &param_rec.primary);
    *out_slice = copied_slice;
}
