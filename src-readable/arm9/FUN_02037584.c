// FUN_02037584 - readable. matched: src/arm9/FUN_02037584.c
/* Classify a stage actor kind ID into collision/behavior tier 0..3. */
#include <psz_stage_col.h>

s32 StageActor_ClassifyKind(u32 kind_id)
{
    if (kind_id == 0x3d || kind_id == 0x3e || kind_id == 0x3f
        || kind_id == 0x41 || kind_id == 0x42 || kind_id == 0x44)
        return 3;
    if (kind_id == 0x10 || kind_id - 0x34 <= 4)
        return 2;
    if (kind_id == 6 || kind_id == 0xe || kind_id == 0x14 || kind_id == 0x1b
        || kind_id == 0x20 || kind_id == 0x22 || kind_id - 0x32 <= 1)
        return 1;
    return 0;
}
