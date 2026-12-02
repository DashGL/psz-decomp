// FUN_0209e788 - readable. matched: src/arm9/FUN_0209e788.c
/* Destroy a stage switch object, clearing sub-HUD state, releasing sub-objects, and freeing heap storage. */
#include <psz_ui_v5.h>

StageSwitchObj *StageSwitchObj_Delete(StageSwitchObj *sw)
{
    s32 switch_kind;

    sw->vtable = g_StageSwitchVtable;
    sw->hit_proxy.vtable = g_StageSwitchSubVtable;
    switch_kind = g_StageSwitchKindMap[sw->switch_data->kind_idx];
    if (switch_kind == g_StageSwitchKindConsts[1] || switch_kind == g_StageSwitchKindConsts[4])
        SubHudMgr_GetInstance()->active_flag = 0;
    StageAnim_Release(sw->anim_d);
    StageAnim_Release(sw->anim_c);
    StageAnim_Release(sw->anim_b);
    StageAnim_Release(sw->anim_a);
    StageEffectObj_Dtor(sw->effect_sub);
    StageHitProxy_Dtor(&sw->hit_proxy);
    StageObj_Dtor(sw);
    psz_delete(sw);
    return sw;
}
