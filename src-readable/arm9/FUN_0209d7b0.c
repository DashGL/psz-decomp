// FUN_0209d7b0 - readable. matched: src/arm9/FUN_0209d7b0.c
/* Allocate and construct a stage fence object from its spawn descriptor. */
#include <psz_ui_v5.h>

StageFenceObj *StageFenceObj_Create(void *spawn_desc)
{
    StageFenceObj *fence = psz_new(STAGE_FENCE_ALLOC_BYTES);

    if (fence)
        fence = StageFenceObj_Ctor(fence, spawn_desc);
    return fence;
}
