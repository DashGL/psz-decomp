// FUN_020357f4 - readable. matched: src/arm9/FUN_020357f4.c
/* Invoke a stage entity's attached sub-handler if non-null, preserving caller r1. */
#include <psz_stage_ext.h>

void StageEntity_InvokeSubHandler(StageEntityNode *entity)
{
    void *handler = entity->sub_handler;
    if (handler)
        StageExt_SubHandlerInvoke(handler);
}
