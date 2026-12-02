// FUN_0209d200 - readable. matched: src/arm9/FUN_0209d200.c
/* Destruct a stage door object by releasing its four animation tracks, effect sub-object, hit proxy, and base. */
#include <psz_ui_v5.h>

StageDoorObj *StageDoorObj_Dtor(StageDoorObj *door)
{
    StageAnim_Release(door->anim_d);
    StageAnim_Release(door->anim_c);
    StageAnim_Release(door->anim_b);
    StageAnim_Release(door->anim_a);
    StageEffectObj_Dtor(door->effect_sub);
    StageHitProxy_Dtor(&door->hit_proxy);
    StageObj_Dtor(door);
    return door;
}
