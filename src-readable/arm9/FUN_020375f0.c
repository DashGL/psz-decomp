// FUN_020375f0 - readable. matched: src/arm9/FUN_020375f0.c
/* Return 1 if the stage actor has an attached child flags block with bit 1 set, else 0. */
#include <psz_stage_col.h>

#ifdef __cplusplus
extern "C" {
#endif

int StageActor_HasActiveChildFlag(StageActor *actor)
{
    int has_flag = 0;
    if (actor->child_flags) {
        int is_set = STAGE_BOOL(actor->child_flags->flags & STAGE_CHILD_FLAG_ACTIVE);
        if (is_set)
            has_flag = 1;
    }
    return has_flag;
}

#ifdef __cplusplus
}
#endif
