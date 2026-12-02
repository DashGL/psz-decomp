// FUN_020a2960 - readable. matched: src/arm9/FUN_020a2960.c
/* Allocate and construct a stage lift object from the supplied spawn descriptor. */
#include <psz_ui_v3.h>

void *StageLiftObj_Create(void *spawn_desc)
{
    void *lift = psz_new(STAGE_LIFT_OBJ_BYTES);

    if (lift)
        lift = StageLiftObj_Ctor(lift, spawn_desc);
    return lift;
}
