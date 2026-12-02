// FUN_0209f9e4 - readable. matched: src/arm9/FUN_0209f9e4.c
/* Advance a stage fade object's opacity toward its target value, spawning an FX burst on target changes. */
#include <psz_ui_v6.h>

void StageFadeObj_TickOpacity(StageFadeObj *obj)
{
    u32 target_fade = UiV6_StageFadeCalcTarget(obj);

    if (target_fade != obj->fade_target) {
        VecFx32 fx_pos;
        obj->fade_target = target_fade;
        fx_pos = obj->pos;
        UiV6_SpawnStageFxAt(STAGE_FADE_FX_GROUP, STAGE_FADE_FX_ID, &fx_pos);
    }
    obj->fade_cur += STAGE_FADE_STEP;
    if (obj->fade_cur > obj->fade_target) {
        u32 clamped = UIV6_TO_U16(obj->fade_target);
        obj->fade_target = clamped;
        obj->fade_cur = clamped;
    }
    UiV6_StageObjSetOpacity(obj, UIV6_TO_U16(STAGE_FADE_OPAQUE_MAX - UIV6_TO_U16(obj->fade_cur)));
    UiV6_StageObjBaseUpdate(obj);
}
