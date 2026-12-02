// FUN_0209b224 - readable. matched: src/arm9/FUN_0209b224.c
/* Destruct a stage container object by releasing its three animation tracks, effect sub-object, hit proxy, and base. */
#include <psz_ui_v5.h>

StageContainerObj *StageContainerObj_Dtor(StageContainerObj *obj)
{
    StageAnim_Release(obj->anim_c);
    StageAnim_Release(obj->anim_b);
    StageAnim_Release(obj->anim_a);
    StageEffectObj_Dtor(obj->effect_sub);
    StageHitProxy_Dtor(&obj->hit_proxy);
    StageObj_Dtor(obj);
    return obj;
}
