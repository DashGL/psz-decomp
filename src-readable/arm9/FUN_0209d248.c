// FUN_0209d248 - readable. matched: src/arm9/FUN_0209d248.c
/* Destroy a stage door object, releasing its animation tracks and sub-objects and freeing heap memory. */
#include <psz_ui_v5.h>

StageDoorObj *StageDoorObj_Delete(StageDoorObj *door)
{
    StageAnim_Release(door->anim_d);
    StageAnim_Release(door->anim_c);
    StageAnim_Release(door->anim_b);
    StageAnim_Release(door->anim_a);
    StageEffectObj_Dtor(door->effect_sub);
    StageHitProxy_Dtor(&door->hit_proxy);
    StageObj_Dtor(door);
    psz_delete(door);
    return door;
}
