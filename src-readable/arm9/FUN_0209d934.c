// FUN_0209d934 - readable. matched: src/arm9/FUN_0209d934.c
/* Destroy a stage fence object, releasing its animation tracks and sub-objects and freeing heap memory. */
#include <psz_ui_v5.h>

StageFenceObj *StageFenceObj_Delete(StageFenceObj *fence)
{
    StageAnim_Release(fence->anim_b);
    StageAnim_Release(fence->anim_a);
    StageEffectObj_Dtor(fence->effect_sub);
    StageHitProxy_Dtor(&fence->hit_proxy);
    StageObj_Dtor(fence);
    psz_delete(fence);
    return fence;
}
