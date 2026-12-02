// FUN_020a2bf4 - readable. matched: src/arm9/FUN_020a2bf4.c
/* Destruct a stage laser object, releasing its beam effects, animation tracks, hit proxy, and base object. */
#include <psz_ui_v5.h>

StageLaserObj *StageLaserObj_Dtor(StageLaserObj *laser)
{
    laser->vtable = g_StageLaserVtable;
    laser->hit_proxy.vtable = g_StageLaserSubVtable;
    StageLaserObj_ReleaseBeams(laser);
    StageEffectObj_Dtor(laser->effect_sub);
    StageAnim_Release(laser->anim_b);
    StageAnim_Release(laser->anim_a);
    StageHitProxy_Dtor(&laser->hit_proxy);
    StageObj_Dtor(laser);
    return laser;
}
