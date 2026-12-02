// FUN_0209d900 - readable. matched: src/arm9/FUN_0209d900.c
/* Destruct a stage fence object by releasing its two animation tracks, effect sub-object, hit proxy, and base. */
#include <psz_ui_v5.h>

StageFenceObj *StageFenceObj_Dtor(StageFenceObj *fence)
{
    StageAnim_Release(fence->anim_b);
    StageAnim_Release(fence->anim_a);
    StageEffectObj_Dtor(fence->effect_sub);
    StageHitProxy_Dtor(&fence->hit_proxy);
    StageObj_Dtor(fence);
    return fence;
}
