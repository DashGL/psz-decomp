// FUN_0209b260 - readable. matched: src/arm9/FUN_0209b260.c
/* Destroy a stage container object, releasing all sub-objects and freeing its heap allocation. */
#include <psz_ui_v5.h>

StageContainerObj *StageContainerObj_Delete(StageContainerObj *obj)
{
    StageAnim_Release(obj->anim_c);
    StageAnim_Release(obj->anim_b);
    StageAnim_Release(obj->anim_a);
    StageEffectObj_Dtor(obj->effect_sub);
    StageHitProxy_Dtor(&obj->hit_proxy);
    StageObj_Dtor(obj);
    psz_delete(obj);
    return obj;
}
