// FUN_020b6fa0 - readable. matched: src/arm9/FUN_020b6fa0.c
/* Look up the fixed-point technique class scale factor for Force characters, defaulting to 1.0. */
#include <psz_engine_v2.h>

s32 CharStat_GetTechClassScale(CharStatBlock *stats, s32 tech_kind)
{
    s32 col_idx = TECH_GROUP_NONE;
    s32 elem_slot = TechKind_ToElementSlot(stats, tech_kind);

    if (elem_slot != TECH_GROUP_NONE)
        col_idx = elem_slot;
    else if (tech_kind == TECH_KIND_RESTA)
        col_idx = TECH_KIND_ELEMENT_SLOTS;
    if (col_idx == TECH_GROUP_NONE)
        return TECH_CLASS_SCALE_UNITY;
    {
        s32 row_idx = TECH_GROUP_NONE;
        s32 race_id = stats->race;
        s32 gender_id = stats->gender;
        s32 class_id = stats->class_type;

        if (class_id == TECH_CLASS_TYPE_FORCE) {
            if (race_id == 0) {
                if (gender_id == 0)
                    row_idx = 0;
                else
                    row_idx = 1;
            } else if (race_id == 1) {
                if (gender_id == 0)
                    row_idx = 2;
                else
                    row_idx = 3;
            }
        }
        if (row_idx == TECH_GROUP_NONE)
            return TECH_CLASS_SCALE_UNITY;
        return g_TechClassScaleTable[row_idx][col_idx];
    }
}
