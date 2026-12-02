// FUN_020aeb34 - readable. matched: src/arm9/FUN_020aeb34.c
/* Copy a stage prop unit's world position and heading into its attached collider when present. */
#include <psz_ui_v3.h>

void StagePropUnit_SyncCollider(StagePropUnit *unit)
{
    if (unit->collider) {
        UiV3_Vec3U32 col_pos = unit->position;

        StageColPair_SetPosition(unit->collider, &col_pos);
        StageColPair_SetHeading(unit->collider, unit->heading);
    }
}
