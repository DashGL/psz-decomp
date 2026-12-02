// FUN_02099ec8 - readable. matched: src/arm9/FUN_02099ec8.c
/* Construct a stage effect object, initialize its curve sub-object, and reset its runtime timers. */
#include <psz_ui_v5.h>

StageEffectObj *StageEffectObj_Ctor(StageEffectObj *obj, const void *init_vec, s32 init_mode)
{
    StageEffectBase_Ctor(obj, init_vec, init_mode);
    StageCurveSub_Init(obj->curve_sub, g_ZeroVecConst, 0, STAGE_EFFECT_CURVE_DEFAULT_ID, 0, 1);
    obj->phase_state = 0;
    obj->active_flag = 0;
    obj->timer_a = 0;
    obj->timer_b = 0;
    StageEffectObj_ResetTimers(obj);
    return obj;
}
